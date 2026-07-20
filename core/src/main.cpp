#include <iostream>
#include <chrono>
#include <random>
#include "fm_index.hpp"

using namespace omni::genomics;
using namespace std::chrono;

std::string generate_synthetic_genome(size_t length) {
    const char bases[] = {'A', 'C', 'G', 'T'};
    std::string genome = "";
    genome.reserve(length);
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 3);
    
    for (size_t i = 0; i < length; i++) {
        genome += bases[dist(rng)];
    }
    return genome;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  OMNI GENOME SYNTHESIZER - CORE ALIGNER" << std::endl;
    std::cout << "  FM-Index / Burrows-Wheeler Transform" << std::endl;
    std::cout << "========================================\n" << std::endl;

    // Simulate a 100,000 base pair genome segment
    size_t genome_size = 100000;
    std::cout << "[System] Generating synthetic genome of size: " << genome_size << " bp" << std::endl;
    std::string genome = generate_synthetic_genome(genome_size);

    // Inject a known sequence at position 50,000
    std::string known_sequence = "ATGCGTACGTTAGCTAGC";
    genome.replace(50000, known_sequence.length(), known_sequence);

    // Build Index
    auto start_build = high_resolution_clock::now();
    FMIndex index(genome);
    auto end_build = high_resolution_clock::now();
    auto build_duration = duration_cast<milliseconds>(end_build - start_build);
    std::cout << "[Benchmark] Index construction took " << build_duration.count() << " ms\n" << std::endl;

    // Search
    std::cout << "[System] Searching for genetic sequence: " << known_sequence << std::endl;
    auto start_search = high_resolution_clock::now();
    std::vector<int> positions = index.search(known_sequence);
    auto end_search = high_resolution_clock::now();
    auto search_duration = duration_cast<microseconds>(end_search - start_search);

    std::cout << "[Benchmark] Sequence alignment completed in " << search_duration.count() << " microseconds!" << std::endl;
    
    if (positions.empty()) {
        std::cout << "[Result] Sequence not found in genome." << std::endl;
    } else {
        std::cout << "[Result] Found exact match at base pair positions:" << std::endl;
        for (int pos : positions) {
            std::cout << "         -> Offset: " << pos << std::endl;
        }
    }

    return 0;
}
