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
 * Compiler: GCC 14.2.0, Standard: C++17
 */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm>

// Sensitive terms that must be redacted from legal documents
const std::vector<std::string> SENSITIVE_TERMS = {
    "Plaintiff",
    "Confidential",
    "SSN",
    "Assets"
};

/**
 * RedactLine - Replaces all occurrences of sensitive terms with [REDACTED]
 * 
 * @param line The text line to process
 * @return A new string with sensitive terms redacted
 * 
 * Implementation Note: This uses case-sensitive matching for legal precision.
 * Uses find-and-replace strategy to avoid regex overhead for simple term matching.
 */
std::string RedactLine(const std::string& line) {
    std::string result = line;
    
    // Process each sensitive term
    for (const auto& term : SENSITIVE_TERMS) {
        size_t pos = 0;
        // Find all occurrences of the term in the line
        while ((pos = result.find(term, pos)) != std::string::npos) {
            result.replace(pos, term.length(), "[REDACTED]");
            pos += 10; // Length of "[REDACTED]" to avoid re-scanning
        }
    }
    
    return result;
}

/**
 * Main entry point for Redact-Core
 * 
 * Usage: redact-core <input_file>
 * Output: Creates <input_file>_redacted.txt with redacted content
 */
int main(int argc, char* argv[]) {
    // Validate command-line arguments
    if (argc != 2) {
        std::cerr << "Error: Invalid arguments.\n";
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }
    
    // Use std::filesystem for robust path handling
    std::filesystem::path inputPath(argv[1]);
    
    // Verify input file exists before processing
    if (!std::filesystem::exists(inputPath)) {
        std::cerr << "Error: File '" << inputPath << "' not found.\n";
        return 1;
    }
    
    // Construct output filename: input_redacted.txt
    std::filesystem::path outputPath = inputPath;
    outputPath.replace_filename(inputPath.stem().string() + "_redacted_cpp.txt");
    
    try {
        // Open input file with strict error checking
        std::ifstream inputFile(inputPath);
        if (!inputFile.is_open()) {
            std::cerr << "Error: Unable to open file '" << inputPath << "' for reading.\n";
            return 1;
        }
        
        // Open output file with strict error checking
        std::ofstream outputFile(outputPath);
        if (!outputFile.is_open()) {
            std::cerr << "Error: Unable to create output file '" << outputPath << "'.\n";
            return 1;
        }
        
        // Process file line-by-line for memory efficiency
        std::string line;
        while (std::getline(inputFile, line)) {
            std::string redactedLine = RedactLine(line);
            outputFile << redactedLine << '\n';
        }
        
        // Close files explicitly for production environments
        inputFile.close();
        outputFile.close();
        
        std::cout << "Redaction complete. Output written to: " << outputPath << '\n';
        
    } catch (const std::exception& e) {
        std::cerr << "Error: File processing failed - " << e.what() << '\n';
        return 1;
    }
    
    return 0;
}
