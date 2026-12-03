#pragma once

#include <vector>

#include "core/common/vec.hpp"

// Αντιστοίχιση του descriptor q του query με τον descriptor i του υποψηφίου
struct Match {
    int q;
    int i;
};

// Για κάθε descriptor του query βρίσκει τους δύο πλησιέστερους στον υποψήφιο και κρατά τον πρώτο αν d1 < rho d2 (Lowe)
std::vector<Match> ratioMatches(const Dataset& descQ, const Dataset& descI, double rho);
