#ifndef COLORIST
#define COLORIST

#include <string>
#include <charconv>
#include <algorithm>
#include <sys/types.h>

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
                    return "ERROR: buffer is to small";
                }
            }
        }
};

#endif
