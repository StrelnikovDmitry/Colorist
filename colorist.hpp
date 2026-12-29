#ifndef COLORIST
#define COLORIST

#include <cmath>
#include <stdexcept>
#include <string>
#include <charconv>
#include <algorithm>
#include <sys/types.h>
#include <system_error>

class Color {
    private:
        double r;
        double g;
        double b;
        double a;

        char hexLength(u_int32_t number) {
            char len = 1;
            len += number > 16;
            len += number > 256;
            len += number > 4096;
            len += number > 65536;
            len += number > 1048576;
            len += number > 16777216;
            len += number > 268435456;
            return len;
        }

        double max() {
            return std::max({r, g, b});
        }

        double min() {
            return std::min({r, g, b});
        }

        double delta() {
            return max() - min();
        }

    public:

        double R() {
            return r;
        }

        double G() {
            return g;
        }

        double B() {
            return b;
        }

        double A() {
            return a;
        }

        void setR(double vr) {
            r = std::clamp(vr, 0.0, 1.0);
        }

        void setG(double vg) {
            g = std::clamp(vg, 0.0, 1.0);
        }

        void setB(double vb) {
            b = std::clamp(vb, 0.0, 1.0);
        }

        void setA(double va) {
            a = std::clamp(va, 0.0, 1.0);
        }

        Color getOpaque() {
            Color cl = *this;
            cl.setA(1.0);
            return cl;
        }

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

        static Color fromHex(std::string str) {
            if (str.length() == 8) {
                u_int32_t number;
                auto [ptr, er] = std::from_chars(str.data(), str.data() + 8, number, 16);
                if (er == std::errc() && ptr == str.data() + 8) {
                    double vr = static_cast<double>(number / u_int32_t(16777216)) / 255;
                    number %= u_int32_t(16777216);
                    double vg = static_cast<double>(number / u_int32_t(65536)) / 255;
                    number %= u_int32_t(65536);
                    double vb = static_cast<double>(number / u_int32_t(256)) / 255;
                    number %= u_int32_t(256);
                    double va = static_cast<double>(number) / 255;
                    return Color(vr, vg, vb, va);
                }
                else {
                    throw std::invalid_argument("Error parsing string as a hexcode");
                }
            }
            else {
                throw std::invalid_argument("Hex code can contain only 8 letters.");
            }
        }

        static Color fromHSL(int H, double S, double L) {
            // normalising
            H = ((H % 360) + 360) % 360;
            S = std::clamp(S, 0.0, 1.0);
            L = std::clamp(L, 0.0, 1.0);

            double C = ( 1 - std::abs( 2 * L - 1 ) ) * S;
            double X = C * (1 - std::abs( std::fmod( H / 60.0, 2 ) - 1 ) );
            double m = L - C/2;

            double vr, vg, vb;
            if (H < 60) {
                vr = C;
                vg = X;
                vb = 0;
            }
            else if (H < 120) {
                vr = X;
                vg = C;
                vb = 0;
            }
            else if (H < 180) {
                vr = 0;
                vg = C;
                vb = X;
            }
            else if (H < 240) {
                vr = 0;
                vg = X;
                vb = C;
            }
            else if (H < 300) {
                vr = X;
                vg = 0;
                vb = C;
            }
            else {
                vr = C;
                vg = 0;
                vb = X;
            }

            return Color(vr + m, vg + m, vb + m);
        }

        std::string toHex() {
            // creating buffer
            char buffer[8] = {'0', '0', '0', '0', '0', '0', '0', '0'};

            // getting hex code
            u_int32_t number = u_int32_t(r*255)*16777216 + u_int32_t(g*255)*65536 + u_int32_t(b*255)*256 + u_int32_t(a*255);

            if (number == 0) {
                return std::string("00000000");
            }
            else {
                char len = hexLength(number);
                // writing to the buffer
                auto [ptr, er] = std::to_chars(buffer + (8 - len), buffer + 8, number, 16);

                if (er == std::errc()) {
                    return std::string(buffer, ptr);
                }
                // IDK what could you possibly do to be in here
                else {
                    throw std::runtime_error("Unknown Error in toHex function");
                }
            }
        }

        // lightness
        double L() {
            return (max() + min()) / 2;
        }

        // saturation
        double S() {
            if (delta() == 0) {
                return 0;
            }
            else {
                return delta() / (1 - std::abs(2*L() - 1));
            }
        }

        // hue
        int H() {
            double c_max = max();
            // if color is gray
            if (delta() == 0) {
                return 0;
            }

            int h;
            if (c_max == r) {
                h = std::round( 60 * std::fmod( ( g-b ) / delta(), 6 ) );
            }
            else if (c_max == g) {
                h = round( 60 * ( ( ( b-r )/delta() ) + 2) );
            }
            else {
                h = round( 60 * ( ( ( r-g ) / delta() ) + 4) );
            }
            // return normalised
            return (h + 360) % 360;
        }

        void setH(double vh) {
            Color cl = Color::fromHSL(vh, S(), L());
            cl.setA(a);
            *this = cl;
        }

        void setS(double vs) {
            Color cl = Color::fromHSL(H(), vs, L());
            cl.setA(a);
            *this = cl;
        }

        void setL(double vl) {
            Color cl = Color::fromHSL(H(), S(), vl);
            cl.setA(a);
            *this = cl;
        }

        Color getLighterBy(double n) {
            Color cl = Color::fromHSL(H(), S(), std::clamp( (L() + n), 0.0, 1.0 ) );
            cl.setA(a);
            return cl;
        }

        void lightenBy(double n) {
            *this = getLighterBy(n);
        }

        Color getSaturatedBy(double n) {
            Color cl = Color::fromHSL(H(), std::clamp( (S() + n), 0.0, 1.0 ), L());
            cl.setA(a);
            return cl;
        }

        void saturateBy(double n) {
            *this = getSaturatedBy(n);
        }

        Color getRotatedHueBy(int n) {
            Color cl = Color::fromHSL((H() + n + 360) % 360, S(), L());
            cl.setA(a);
            return cl;
        }

        void rotateHueBy(int n) {
            *this = getRotatedHueBy(n);
        }
};

#endif
