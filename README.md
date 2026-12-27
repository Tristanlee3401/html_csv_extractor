# html_csv_extractor

A lightweight JavaScript bookmarklet that lets you export individual HTML
tables from any webpage as CSV files.

## Features

- Detects HTML tables on the current webpage.
- Highlights tables when hovering over them.
- Exports the selected table as a CSV file.
- Escapes quotation marks according to CSV conventions.
- Preserves Unicode characters.
- Includes a UTF-8 BOM for spreadsheet compatibility.
- Supports `esc` to cancel selection.

## Compatibility

### Browsers

The bookmarklet should work in modern browsers that support JavaScript
URLs in bookmarks.

| Browser | Support |
| --- | --- |
| Chrome | Supported |
| Firefox | Supported |
| Safari | Supported |
| Microsoft Edge | Supported |
| Brave | Supported |
| Opera | Supported |

Some browsers restrict JavaScript bookmarklets on internal pages,
extension pages, or other protected websites.

### Operating systems

The bookmarklet itself is platform-independent.

| Operating system | Support |
| --- | --- |
| macOS | Supported |
| Linux | Supported |
| Windows | Supported |

Linux requires at least one supported clipboard utility.

## Installation

### Requirements

- A C compiler supporting C11.
- A supported desktop browser.
- A clipboard utility if on linux.

### 1. Download the repository

Clone the repository:

```sh
git clone https://github.com/Tristanlee3401/html_csv_extractor.git
cd html_csv_extractor
```

Alternatively, download the repository from GitHub.

### 2. Compile the installer

The installer is written in C11 and uses native operating system
clipboard functionality.

#### macOS and Linux

```sh
cc -std=c11 -Wall -Wextra -Wpedantic \
    -o bootstrap bootstrap.c
```

#### Windows (MinGW-w64)

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic `
    -o bootstrap.exe bootstrap.c
```

### 3. Copy the bookmarklet

Run the compiled installer from the repository directory.

#### macOS/Linux

```sh
./bootstrap
```

#### Windows

```sh
.\bootstrap.exe
```

The installer reads console.min.js, prepares the JavaScript bookmark
URL, and copies it to the system clipboard.

#### 4. Add the bookmark to your browser

1. Open your browser's bookmark manager.
2. Create a new bookmark.
3. Name it `Export HTML Table`.
4. Paste the clipboard contents into the URL field.
5. Save the bookmark.

## Usage

1. Navigate to a webpage containing HTML tables.
2. Click the `Export HTML Table` bookmark.
3. Hover over a table to highlight it.
4. Click the table you want to export.
5. The browser downloads the selected table as `table.csv`.

Press `Escape` to cancel selection without downloading anything.

## Development

### Project structure

```text
html_csv_extractor/
├── bootstrap.c         // Installer helper source
├── bootstrap           // Compiled installer helper
├── console.js          // Readable JavaScript source
├── console.min.js      // Minified bookmarklet
├── README.md
└── test.html           // Test HTML page with tables
```

### Requirements

- A modern JavaScript runtime for the browser.
- Node.js and npm are optional, only needed to regenerate the
  minified source.
- Terser is used to minify the JavaScript.

### Regenerate the bookmarklet

After modifying `console.js`, run:

```sh
npx terser console.js --compress --mangle \
    --output console.min.js
```

Recompile and run the installer to copy the updated bookmarklet.

## Limitations

- Only HTML tables in the current document are supported.
- Cell contents are exported as text, not HTML.
- Formatting, CSS, links, and other metadata are not preserved.
- The exported filename is always `table.csv`.
- Browser security restrictions may prevent bookmarklets from
  executing on certain pages.

## License

GNU GPL
