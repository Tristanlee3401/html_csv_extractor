#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "console.min.js"
#define PREFIX "javascript:"

#ifdef _WIN32

#include <window.h>

static char *read_bookmarklet(void) {
	size_t size = strlen(bookmarklet);
	int length = MultiByteToWideChar(
		CP_UTF8, MB_ERR_INVALID_CHARS,
		bookmarklet, (int)size, NULL, 0
	);

	if (length == 0) {
		fprintf(stderr, "Error: invalid UTF-8.\n");
		return 1;
	}

	HGLOBAL memory = GlobalAlloc(
		GMEM_MOVEABLE, ((size_t)length + 1) * sizeof(WCHAR)
	};

	if (memory == NULL) {
		fprintf(stderr, "Error: clipboard allocation failed.\n");
		return 1;
	}

	WCHAR *buffer = GlobalLock(memory);
	if (buffer == NULL) {
		GlobalFree(memory)
		fprintf(stderr, "Error: clipboard memory lock failed.\n");
		return 1;
	}

	MultiByteToWideChar(
		CP_UTF8, MB_ERR_INVALID_CHARS,
		bookmarklet, (int)size, buffer, length
	);
	buffer[length] = L'\0';
	GlobalUnlock(memory);

	if (!OpenClipboard(NULL)) {
		GlobalFree(memory);
		fprintf(stderr, "Error: cannot open clipboard.\n");
		return 1;
	}
	
	if (!EmptyClipboard() ||
		SetClipboardData(CF_UNICODETEXT, memory) == NULL) {
		CloseClipboard();
		GlobalFree(memory);
		fprintf(stderr, "Error: cannot set clipboard data.\n");
		return 1;
	}

	CloseClipboard();
	return 0;
}

#elif defined(__APPLE__)

#include <sys/wait.h>

static int copy_bookmarklet(const char *bookmarklet) {
	FILE *pipe = popen("pbcopy", "w");
	if (pipe == NULL) {
		perror("pbcopy");
		return 1;
	}

	size_t size = strlen(bookmarklet);
	size_t written = fwrite(bookmarklet, 1, size, pipe);

	int status = pclose(pipe);

	if (written != size || status == -1 ||
	    !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
		fprintf(stderr, "Error: clipboard operation failed.\n");
		return 1;
	}

	return 0;
}

#elif defined(__linux__)

#include <sys/wait.h>
#include <unistd.h>

static int copy_bookmarklet(const char *bookmarklet) {
	const char *commands[][4] = {
		{"wl-copy", NULL, NULL, NULL},
		{"xlip", "-selection", "clipboard", NULL},
		{"xsel", "--clipboard", "--input", NULL}
	};

	const char *programs[] = {
		"wl-copy", "xclip", "xsel"
	};

	for (size_t i = 0; i < 3; i++) {
		char *path = getenv("PATH");
		if (path == NULL)
			break;

		char *paths = strdup(path);
		if (paths == NULL)
			return 1;

		char *directory = strtok(paths, ":");
		int found = 0;

		while (directory != NULL) {
			char candidate[4096];

			if (snprintf(candidate, sizeof(candidate),
			    "%s/%s", directory, programs[i]) <
			    (int)sizeof(candidate) &&
			    access(candidate, X_OK) == 0) {
				found = 1;
				break;
			}

			directory = strtok(NULL, ":");
		}

		free(paths);

		if (!found)
			continue;

		FILE *pipe = popen(commands[i][0], "w");
		if (pipe == NULL)
			continue;
		
		size_t size = strlen(bookmarklet);
		size_t written = fwrite(bookmarklet, 1, size, pipe);

		int status = pclose(pipe);

		if (written == size && status != -1 &&
		    WIFEXITED(status) && WEXITSTATUS(status) == 0)
			return 0;
	}

	fprintf(stderr,
		"Error: no working clipboard utility found.\n"
		"Install wl-copy, xclip or xsel.\n"
	);

	return 1;
}

#else

#error "Unsupported operating system"

#endif

static char *read_bookmarklet(void) {
	FILE *file = fopen(FILE_NAME, "rb");
	if (file == NULL) {
		perror(FILE_NAME);
		return NULL;
	}

	if (fseek(file, 0, SEEK_END) != 0) {
		fclose(file);
		perror("fseek");
		return NULL;
	}

	long size = ftell(file);
	if (size <= 0) {
		fclose(file);
		fprintf(stderr, "Error: bookmarklet is empty.\n");
		return NULL;
	}

	rewind(file);

	char *data = malloc((size_t)size + 1);
	if (data == NULL) {
		fclose(file);
		perror("malloc");
		return NULL;
	}

	size_t read_size = fread(data, 1, (size_t)size, file);
	if (read_size != (size_t)size || ferror(file)) {
		fclose(file);
		free(data);
		fprintf(stderr, "Error: could not read bookmarklet.\n");
		return NULL;
	}

	fclose(file);
	data[read_size] = '\0';

	while (read_size > 0 &&
	       (data[read_size - 1] == '\n' ||
	        data[read_size - 1] == '\r' ||
	        data[read_size - 1] == ' ' ||
	        data[read_size - 1] == '\t')) {
		data[--read_size] = '\0';
	}

	if (read_size == 0) {
		free(data);
		fprintf(stderr, "Error: bookmarklet is empty.\n");
		return NULL;
	}

	return data;
}

static char *make_bookmarklet(const char *source) {
	if (strncmp(source, PREFIX, strlen(PREFIX)) == 0)
		return strdup(source);

	size_t size = strlen(PREFIX) + strlen(source) + 1;
	char *bookmarklet = malloc(size);

	if (bookmarklet == NULL) {
		perror("malloc");
		return NULL;
	}

	snprintf(bookmarklet, size, "%s%s", PREFIX, source);
	return bookmarklet;
}

int main(void) {
	char *source = read_bookmarklet();
	if (source == NULL)
		return EXIT_FAILURE;

	char *bookmarklet = make_bookmarklet(source);
	free(source);

	if (bookmarklet == NULL)
		return EXIT_FAILURE;
	
	if (copy_bookmarklet(bookmarklet) != 0) {
		free(bookmarklet);
		return EXIT_FAILURE;
	}

	free(bookmarklet);

	printf("Bookmarklet copied to clipboard.\n");
	printf("Paste it into your browser bookmark URL.\n");

	return EXIT_SUCCESS;
}
