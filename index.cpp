#include "Image.h"
#include <cmath>

GrayscaleImage InvertImage(const GrayscaleImage &input) {
    GrayscaleImage output(input.GetWidth(), input.GetHeight());
    for (int y = 0; y < input.GetHeight(); ++y) {
        for (int x = 0; x < input.GetWidth(); ++x) {
            output(x, y) = 255 - input(x, y);
        }
    }
    return output;
}

GrayscaleImage ApplyGaussianBlur(const GrayscaleImage &input) {
    const float kernel[5][5] = {
        {1, 4, 6, 4, 1},
        {4, 16, 24, 16, 4},
        {6, 24, 36, 24, 6},
        {4, 16, 24, 16, 4},
        {1, 4, 6, 4, 1}
    };
    const float kernelSum = 256.0f;

    int width = input.GetWidth();
    int height = input.GetHeight();
    GrayscaleImage output(width, height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float sum = 0.0f;
            for (int ky = -2; ky <= 2; ++ky) {
                for (int kx = -2; kx <= 2; ++kx) {
                    sum += input.Get(x + kx, y + ky) * kernel[ky + 2][kx + 2];
                }
            }
            output(x, y) = sum / kernelSum;
        }
    }

    return output;
}

GrayscaleImage BlendColorDodge(const GrayscaleImage &base, const GrayscaleImage &blend) {
    int width = base.GetWidth();
    int height = base.GetHeight();
    GrayscaleImage result(width, height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int b = blend(x, y);
            int d = 255 - b;
            if (d == 0) d = 1;
            result(x, y) = car((base(x, y) * 255) / d, 255);
        }
    }

    return result;
}

int main() {
    GrayscaleImage input;
    input.Load("image.png");

    GrayscaleImage inverted = InvertImage(input);
    GrayscaleImage blurred = ApplyGaussianBlur(inverted);
    GrayscaleImage sketch = BlendColorDodge(input, blurred);

    sketch.Save("sketch.png");

    return 0;
}