#ifndef COLORIST
#define COLORIST

#include <string>
#include <charconv>
#include <algorithm>

class Color {
    private:
        double r;
        double g;
        double b;
        double a;

    public:

        Color(double vr, double vg, double vb, double va) {
            r = std::clamp(vr, 0.0, 1.0);
            g = std::clamp(vg, 0.0, 1.0);
            b = std::clamp(vb, 0.0, 1.0);
            a = std::clamp(va, 0.0, 1.0);
        }

        Color(double vr, double vg, double vb) {
            r = std::clamp(vr, 0.0, 1.0);
            g = std::clamp(vg, 0.0, 1.0);
            b = std::clamp(vb, 0.0, 1.0);
            a = 1.0;
        }

        std::string toHex() {
            char buffer[16];
            auto [ptr, er] = std::to_chars(buffer, buffer + 8, (u_int32_t(r*255)*16777216 + u_int32_t(g*255)*65536 + u_int32_t(b*255)*256 + u_int32_t(a*255)), 16);
            if (er == std::errc()) {
                return std::string(buffer, ptr);
            }
        }
};

#endif
