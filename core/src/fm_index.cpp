#include "fm_index.hpp"
#include <algorithm>
#include <numeric>
#include <iostream>

namespace omni {
    namespace genomics {

        FMIndex::FMIndex(const std::string& genome) {
            // Append the end-of-string character '$' which is lexicographically smallest
            original_genome = genome + "$";
            std::cout << "[Core] Initializing FM-Index for genome of size: " << original_genome.size() << std::endl;
            
            buildSuffixArray();
            buildBWT();
            buildCArray();
            buildOccArray();
            std::cout << "[Core] Index construction complete. BWT size: " << bwt_string.size() << " bytes." << std::endl;
        }

        void FMIndex::buildSuffixArray() {
            int n = original_genome.length();
            suffix_array.resize(n);
            std::iota(suffix_array.begin(), suffix_array.end(), 0);

            // Simple O(n^2 log n) sorting for simulation purposes.
            // In production (Bowtie2), this uses a linear time O(n) suffix array construction algorithm (e.g., SA-IS).
            std::sort(suffix_array.begin(), suffix_array.end(),
                [this](int a, int b) {
                    return original_genome.substr(a) < original_genome.substr(b);
                });
        }

        void FMIndex::buildBWT() {
            int n = original_genome.length();
            bwt_string = "";
            for (int i = 0; i < n; i++) {
                if (suffix_array[i] == 0) {
                    bwt_string += original_genome[n - 1];
                } else {
                    bwt_string += original_genome[suffix_array[i] - 1];
                }
            }
        }

        void FMIndex::buildCArray() {
            std::map<char, int> counts;
            for (char c : original_genome) counts[c]++;

            int total = 0;
            // The characters are typically $, A, C, G, N, T
            for (auto const& [key, val] : counts) {
                c_array[key] = total;
                total += val;
            }
        }

        void FMIndex::buildOccArray() {
            int n = bwt_string.length();
            occ_array.resize(n + 1);
            
            std::map<char, int> current_counts;
            current_counts['A'] = 0; current_counts['C'] = 0;
            current_counts['G'] = 0; current_counts['T'] = 0;
            current_counts['$'] = 0;

            occ_array[0] = current_counts;
            for (int i = 0; i < n; i++) {
                current_counts[bwt_string[i]]++;
                occ_array[i + 1] = current_counts;
            }
        }

        std::vector<int> FMIndex::search(const std::string& pattern) {
            int i = pattern.length() - 1;
            char c = pattern[i];
            
            if (c_array.find(c) == c_array.end()) return {};

            int first = c_array[c];
            int last = original_genome.length() - 1;
            
            // Find the boundary of the next character
            auto it = c_array.upper_bound(c);
            if (it != c_array.end()) {
                last = it->second - 1;
            }

            // Backward Search
            while (first <= last && i >= 1) {
                c = pattern[i - 1];
                if (c_array.find(c) == c_array.end()) return {}; // Char not in genome

                first = c_array[c] + occ_array[first][c];
                last = c_array[c] + occ_array[last + 1][c] - 1;
                i--;
            }

            std::vector<int> results;
            if (last >= first) {
                for (int j = first; j <= last; j++) {
                    results.push_back(suffix_array[j]);
                }
            }
            std::sort(results.begin(), results.end());
            return results;
        }

    } // namespace genomics
} // namespace omni
