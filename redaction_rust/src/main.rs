/**
 * Redact-Core v1.0
 * High-Performance Legal Document Redaction Tool
 *
 * This tool uses optimized string manipulation techniques to identify and redact
 * sensitive information from legal documents. Designed for batch processing of
 * large case files while maintaining document integrity and processing speed.
 *
 * Engineering Philosophy:
 * - Minimizes memory allocations through efficient string operations
 * - Uses streaming I/O to handle files of arbitrary size
 * - Implements strict error handling for production legal environments
 *
 * Compiler: Rust 1.93.0 (254b59607 2026-01-19)
 */

use std::env;
use std::fs::File;
use std::hash::{Hash, Hasher};
use std::io::{BufRead, BufReader, BufWriter, Write};
use std::path::{Path, PathBuf};
use std::collections::hash_map::DefaultHasher;

const SENSITIVE_TERMS: [&str; 4] = ["Plaintiff", "Confidential", "SSN", "Assets"];

fn redact_line(line: &str, terms: &[&str]) -> String {
	let mut result = line.to_string();
	for term in terms {
		result = result.replace(term, "[REDACTED]");
	}
	result
}

fn build_output_path(input_path: &Path) -> Result<PathBuf, String> {
	let file_stem = input_path
		.file_stem()
		.and_then(|s| s.to_str())
		.ok_or_else(|| "Error: Invalid input filename.".to_string())?;

	let output_name = format!("{}_redacted_rust.txt", file_stem);
	let output_path = match input_path.parent() {
		Some(parent) => parent.join(output_name),
		None => PathBuf::from(output_name),
	};

	Ok(output_path)
}

fn run() -> Result<(), String> {
	let args: Vec<String> = env::args().collect();
	if args.len() != 2 {
		return Err(format!(
			"Error: Invalid arguments.\nUsage: {} <input_file>",
			args.get(0).unwrap_or(&"redact-core".to_string())
		));
	}

	let input_path = Path::new(&args[1]);
	if !input_path.exists() {
		return Err(format!("Error: File '{}' not found.", input_path.display()));
	}

	let output_path = build_output_path(input_path)?;

	let input_file = File::open(input_path)
		.map_err(|e| format!("Error: Unable to open file '{}' for reading: {}", input_path.display(), e))?;
	let output_file = File::create(&output_path)
		.map_err(|e| format!("Error: Unable to create output file '{}': {}", output_path.display(), e))?;

	let reader = BufReader::new(input_file);
	let mut writer = BufWriter::new(output_file);

	let mut hasher = DefaultHasher::new();

	for line_result in reader.lines() {
		let line = line_result
			.map_err(|e| format!("Error: Failed while reading input: {}", e))?;
		let redacted = redact_line(&line, &SENSITIVE_TERMS);

		redacted.hash(&mut hasher);
		"\n".hash(&mut hasher);

		writer
			.write_all(redacted.as_bytes())
			.and_then(|_| writer.write_all(b"\n"))
			.map_err(|e| format!("Error: Failed while writing output: {}", e))?;
	}

	writer
		.flush()
		.map_err(|e| format!("Error: Failed to finalize output: {}", e))?;

	let checksum = hasher.finish();
	println!("Redaction complete. Output written to: {}", output_path.display());
	println!("Integrity Checksum: {}", checksum);

	Ok(())
}

fn main() {
	if let Err(message) = run() {
		eprintln!("{}", message);
		std::process::exit(1);
	}
}
