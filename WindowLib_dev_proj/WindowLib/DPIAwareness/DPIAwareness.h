#ifndef WINDOWLIB_DPI_AWARENESS_H_
#define WINDOWLIB_DPI_AWARENESS_H_

#include <utility>

struct DPIAwareness
{
private:
    static int &GetDPIRef() {
        static int dpi = 96;
        return dpi;
    }

    DPIAwareness();

public:
    static void AwareProcess();

    static int GetDPI() {
        return GetDPIRef();
    }

    static constexpr int Upscale(int val) {
        return val * GetDPI() / 96;
    }

    static constexpr std::pair<int, int> Upscale(std::pair<int, int> val) {
        return { Upscale(val.first), Upscale(val.second) };
    }

    static constexpr int Downscale(int val) {
        return val * 96 / GetDPI();
    }

    static constexpr std::pair<int, int> Downscale(std::pair<int, int> val) {
        return { Downscale(val.first), Downscale(val.second) };
    }
};

#endif /* WINDOWLIB_DPI_AWARENESS_H_ */
