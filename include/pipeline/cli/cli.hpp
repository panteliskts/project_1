#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "../../core/lsh/hypercube.hpp"
#include "../../core/ivf/ivfflat.hpp"
#include "../../core/ivf/ivfpq.hpp"
#include "../../core/lsh/lsh.hpp"
#include "../../core/common/search_index.hpp"
#include "../../core/geometry/ransac.hpp"

// Ποια μέθοδος αναζήτησης επιλέχθηκε από τη γραμμή εντολών
enum class Method { None, Exact, LSH, Hypercube, IVFFlat, IVFPQ };
// Όλες οι παράμετροι της γραμμής εντολών, μία ανά flag
struct Options {
    std::string hpDir;          // -hp
    std::string mirDir;         // -mir
    std::string splitFile;      // -split
    std::string set;            // -set validation|test
    std::string outFile;        // -o
    std::string cacheDir;       // -cached vocabulary and vectors
    int vocab = 256;            // -vocab, K
    int S = 500;                // -S
    int D = 1000;               // -D
    uint64_t seed = 1;          // -seed
    
    Method method = Method::None;
    LSHParams lsh;
    HypercubeParams cube;
    IVFFlatParams ivfflat;
    IVFPQParams ivfpq;

    // Μόνο για το ./verify
    int C = 50;                 // -C
    double rho = 0.8;           // -rho
    RansacParams ransac;        // -tau, -T, -p, -adaptive
    bool byMatches = false;     // -rerank matches
};

// Διαβάζει τις παραμέτρους. Με verify = true δέχεται και ελέγχει και αυτές του ./verify
Options parseArgs(int argc, char** argv, bool verify = false);

// Το μήνυμα χρήσης του ./search ή του ./verify
std::string usage(bool verify = false);

// Φτιάχνει τη μέθοδο αναζήτησης που επιλέχθηκε, με τις παραμέτρους της
std::unique_ptr<SearchIndex> makeIndex(const Options& o);