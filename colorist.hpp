#ifndef COLORIST
#define COLORIST

#include <string>
#include <charconv>

class Color {
    private:
        double r;
        double g;
        double b;
        double a;

    public:
        Color(double vr, double vg, double vb) {
            r = vr;
            g = vg;
            b = vb;
            a = 1.0;
        }

        Color(double vr, double vg, double vb, double va) {
            r = vr;
            g = vg;
            b = vb;
            a = va;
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
