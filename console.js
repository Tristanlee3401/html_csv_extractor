(() => {
	const file_name = 'table.csv';
	const mime_type = 'text/csv;charset=utf-8';
	const byte_order_mark = '\ufeff';
	const highlight_style = '3px solid #2196f3';

	function csv_cell(cell) {
		const text = cell.innerText.trim();
		const escaped_text = text.replace(/"/g, '""');

		return `"${escaped_text}"`;
	}

	function csv_row(row) {
		return [...row.cells].map(csv_cell).join(',');
	}

	function table_to_csv(table) {
		return [...table.rows].map(csv_row).join('\r\n');
	}

	function download_csv(csv) {
		const blob = new Blob(
			[byte_order_mark + csv],
			{ type: mime_type }
		);

		const url = URL.createObjectURL(blob);
		const link = document.createElement('a');

		link.href = url;
		link.download = file_name;

		document.body.appendChild(link);
		link.click();
		link.remove();

		setTimeout(() => URL.revokeObjectURL(url), 1000);
	}

	function restore_style(table) {
		const original_style = original_styles.get(table);

		table.style.outline = original_style.outline;
		table.style.outlineOffset = original_style.outline_offset;
		table.style.cursor = original_style.cursor;
	}

	function cleanup() {
		for (const table of tables) {
			table.removeEventListener('mouseenter', handle_mouseenter);
			table.removeEventListener('mouseleave', handle_mouseleave);
			table.removeEventListener('click', handle_click);

			restore_style(table);
		}

		window.removeEventListener('keydown', handle_keydown, true);
	}

	function handle_mouseenter(event) {
		const table = event.currentTarget;

		table.style.outline = highlight_style;
		table.style.outlineOffset = '2px';
		table.style.cursor = 'pointer';
	}

	function handle_mouseleave(event) {
		restore_style(event.currentTarget);
	}

	function handle_click(event) {
		event.preventDefault();
		event.stopPropagation();
		event.stopImmediatePropagation();

		const table = event.currentTarget;
		const csv = table_to_csv(table);

		cleanup();
		download_csv(csv);
	}

	function handle_keydown(event) {
		if (event.key !== 'Escape') {
			return;
		}

		cleanup();
		console.log('Table selection cancelled.');
	}

	const tables = document.querySelectorAll('table');
	const original_styles = new Map();

	if (tables.length === 0) {
		alert('No HTML tables found on this page');
		return;
	}

	for (const table of tables) {
		original_styles.set(table, {
			outline: table.style.outline,
			outline_offset: table.style.outlineOffset,
			cursor: table.style.cursor
		});

		table.addEventListener('mouseenter', handle_mouseenter);
		table.addEventListener('mouseleave', handle_mouseleave);
		table.addEventListener('click', handle_click);
	}

	window.addEventListener('keydown', handle_keydown, true);
})();
