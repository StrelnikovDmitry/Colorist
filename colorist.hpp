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
};

#endif
