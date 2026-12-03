#pragma once

#include <cmath>
#include <vector>

#include <Eigen/Dense>

// Σημείο στο επίπεδο της εικόνας, σε pixels
using Point2 = Eigen::Vector2d;

// Ευκλείδεια απόσταση δύο σημείων
inline double dist(const Point2& a, const Point2& b) { return std::hypot(a.x() - b.x(), a.y() - b.y()); }

// Κανονικοποιημένο DLT: H με dst ~ H src από n >= 4 αντιστοιχίσεις. Επιστρέφει false αν δεν βγαίνει έγκυρη H
bool fitHomography(const std::vector<Point2>& src, const std::vector<Point2>& dst, Eigen::Matrix3d& H);

// Προβολή του p με την H, false αν ο παρονομαστής είναι σχεδόν μηδέν
bool project(const Eigen::Matrix3d& H, const Point2& p, Point2& out);

// Έγκυρη είναι μια H με πεπερασμένα στοιχεία που δεν είναι σχεδόν ιδιάζουσα
bool isValidHomography(const Eigen::Matrix3d& H);

// Μέση απόσταση των 4 γωνιών της εικόνας όταν προβάλλονται με την H και με την Hgt του HPatches
double cornerError(const Eigen::Matrix3d& H, const Eigen::Matrix3d& Hgt, int width, int height);
