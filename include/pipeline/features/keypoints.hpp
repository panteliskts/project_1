#pragma once

#include <string>
#include <vector>

#include "core/common/vec.hpp"
#include "core/geometry/hmgraph.hpp"

// Τα SIFT keypoints μιας εικόνας: μέγεθος, θέσεις και descriptors (μία γραμμή ανά keypoint)
struct ImageFeatures {
    int width = 0;
    int height = 0;
    std::vector<Point2> points;
    Dataset desc;
};

// Διαβάζει τα keypoints από το cache ή τα υπολογίζει και τα αποθηκεύει. Με κενό cacheDir δεν γράφει τίποτα
std::vector<ImageFeatures> loadOrExtractFeatures(const std::vector<std::string>& paths, const std::string& cacheDir);