#ifndef FM_INDEX_HPP
#define FM_INDEX_HPP

#include <string>
#include <vector>
#include <map>

namespace omni {
    namespace genomics {

        /**
         * @brief FM-Index Core Engine for Ultra-Fast Substring Matching
         * 
         * The FM-Index (Ferragina-Manzini index) is a compressed data structure 
         * based on the Burrows-Wheeler Transform (BWT). It allows for exact string 
         * matching in a highly compressed text, which is the foundation of modern 
         * genomic aligners like Bowtie and BWA.
         */
        class FMIndex {
        private:
            std::string original_genome;
            std::string bwt_string;
            std::map<char, int> c_array; // Count array: number of lexicographically smaller characters
            std::vector<std::map<char, int>> occ_array; // Occurrence array (Checkpoint matrix)

            std::vector<int> suffix_array; // To resolve actual positions

            void buildSuffixArray();
            void buildBWT();
            void buildCArray();
            void buildOccArray();

        public:
            FMIndex(const std::string& genome);
            
            /**
             * @brief Search for a genetic sequence in the indexed genome.
             * @param pattern The DNA sequence to find (e.g., "ATGC")
             * @return A vector of positions where the pattern occurs in the original genome.
             */
            std::vector<int> search(const std::string& pattern);
            
            // Debugging / Inspection
            std::string getBWT() const { return bwt_string; }
            size_t getIndexSize() const { return bwt_string.size(); }
        };

    } // namespace genomics
} // namespace omni

#endif // FM_INDEX_HPP
