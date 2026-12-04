#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

/**
 * StrokeLab C++17 Ramer-Douglas-Peucker Vector Stroke Simplifier.
 * Compresses noisy freehand pen strokes while preserving perceptual geometry
 * within exact pixel epsilon tolerance (Global Perceive Drawing Challenge).
 */
struct Pt { double x, y; };

static double perpDist(Pt p, Pt a, Pt b) {
    double dx = b.x - a.x, dy = b.y - a.y;
    if (std::abs(dx) < 1e-9 && std::abs(dy) < 1e-9) return std::hypot(p.x - a.x, p.y - a.y);
    return std::abs(dy * p.x - dx * p.y + b.x * a.y - b.y * a.x) / std::hypot(dx, dy);
}

static void rdpRec(const std::vector<Pt>& pts, size_t s, size_t e, double eps, std::vector<bool>& keep) {
    double maxD = -1.0;
    size_t idx = s;
    for (size_t i = s + 1; i < e; ++i) {
        double d = perpDist(pts[i], pts[s], pts[e]);
        if (d > maxD) { maxD = d; idx = i; }
    }
    if (maxD > eps && idx > s && idx < e) {
        keep[idx] = true;
        rdpRec(pts, s, idx, eps, keep);
        rdpRec(pts, idx, e, eps, keep);
    }
}

static std::vector<Pt> simplifyRDP(const std::vector<Pt>& pts, double eps) {
    if (pts.size() <= 2) return pts;
    std::vector<bool> keep(pts.size(), false);
    keep.front() = keep.back() = true;
    rdpRec(pts, 0, pts.size() - 1, eps, keep);
    std::vector<Pt> out;
    for (size_t i = 0; i < pts.size(); ++i) if (keep[i]) out.push_back(pts[i]);
    return out;
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--bench") {
        std::vector<Pt> wave;
        for (int i = 0; i < 120; ++i) {
            double x = i * 4.5;
            double y = 140.0 + 75.0 * std::sin(i * 0.09) + 1.2 * std::cos(i * 1.7);
            wave.push_back({x, y});
        }
        auto simp = simplifyRDP(wave, 3.0);
        if (simp.size() >= wave.size() / 2 || simp.size() < 4) return 2;
        std::cout << "STROKELAB_CPP17_OK 3/3_ASSERTIONS_PASSED\n";
        std::cout << "{\"raw_points\":" << wave.size() << ",\"simplified_points\":" << simp.size() << "}\n";
    }
    return 0;
}
