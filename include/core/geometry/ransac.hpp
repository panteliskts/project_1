#pragma once

#include <cstdint>
#include <limits>
#include <vector>

#include "core/geometry/hmgraph.hpp"

// Παράμετροι του RANSAC
struct RansacParams {
    double tau = 3.0;       // κατώφλι σφάλματος επαναπροβολής σε pixels
    int maxIters = 2000;    // μέγιστες δοκιμές
    double p = 0.99;        // πιθανότητα για το προσαρμοζόμενο όριο δοκιμών
    bool adaptive = true;   // αν το όριο δοκιμών μικραίνει όταν βρίσκουμε πολλά inliers
    uint64_t seed = 1;
};

// Αποτέλεσμα του RANSAC για ένα ζεύγος εικόνων
struct RansacResult {
    bool valid = false;
    Eigen::Matrix3d H = Eigen::Matrix3d::Zero();
    int inliers = 0;        // inliers της τελικής H, 0 αν δεν βρέθηκε έγκυρη
    double medianError = std::numeric_limits<double>::infinity();  // διάμεσο σφάλμα των inliers
};

// Ομογραφία από src σε dst: δοκιμές με τυχαίες τετράδες, refit στα inliers της καλύτερης και τελικός έλεγχος όλων
RansacResult ransacHomography(const std::vector<Point2>& src, const std::vector<Point2>& dst,
                              const RansacParams& params);

// Πόσες δοκιμές χρειάζονται ώστε με πιθανότητα p να πάρουμε μία τετράδα μόνο από inliers, όταν το ποσοστό τους είναι w
int adaptiveIterations(double w, double p, int maxIters);
