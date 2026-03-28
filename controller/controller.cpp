#include "controller.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <cstdint>

#include "bmp/bmp_reader.h"
#include "bmp/bmp_writer.h"
#include "filters/crop.h"
#include "filters/edge_detection.h"
#include "filters/filter.h"
#include "filters/gaussian_blur.h"
#include "filters/grayscale.h"
#include "filters/negative.h"
#include "filters/sharpening.h"

namespace {
size_t ParseSizeT(const std::string& s) {
    size_t pos = 0;
    uint64_t value = std::stoull(s, &pos);
    if (pos != s.size()) {
        throw std::runtime_error("Invalid integer argument: " + s);
    }
    return static_cast<size_t>(value);
}

double ParseDouble(const std::string& s) {
    size_t pos = 0;
    double value = std::stod(s, &pos);
    if (pos != s.size()) {
        throw std::runtime_error("Invalid floating-point argument: " + s);
    }
    return value;
}
}  // namespace

void Controller::Run(int argc, char** argv) {
    if (argc == 1) {
        throw std::runtime_error(
            "Usage: image_processor <input.bmp> <output.bmp> "
            "[-crop w h] [-gs] [-neg] [-sharp] [-edge threshold] [-blur sigma]");
    }

    if (argc < 3) {
        throw std::runtime_error("Not enough arguments");
    }

    const std::string input_path = argv[1];
    const std::string output_path = argv[2];

    std::vector<std::unique_ptr<Filter>> filters;

    int i = 3;
    while (i < argc) {
        std::string arg = argv[i];

        if (arg == "-crop") {
            if (i + 2 >= argc) {
                throw std::runtime_error("Filter -crop requires 2 parameters");
            }
            filters.push_back(std::make_unique<Crop>(ParseSizeT(argv[i + 1]), ParseSizeT(argv[i + 2])));
            i += 3;
        } else if (arg == "-gs") {
            filters.push_back(std::make_unique<Grayscale>());
            ++i;
        } else if (arg == "-neg") {
            filters.push_back(std::make_unique<Negative>());
            ++i;
        } else if (arg == "-sharp") {
            filters.push_back(std::make_unique<Sharpening>());
            ++i;
        } else if (arg == "-edge") {
            if (i + 1 >= argc) {
                throw std::runtime_error("Filter -edge requires 1 parameter");
            }
            filters.push_back(std::make_unique<EdgeDetection>(ParseDouble(argv[i + 1])));
            i += 2;
        } else if (arg == "-blur") {
            if (i + 1 >= argc) {
                throw std::runtime_error("Filter -blur requires 1 parameter");
            }
            filters.push_back(std::make_unique<GaussianBlur>(ParseDouble(argv[i + 1])));
            i += 2;
        } else {
            throw std::runtime_error("Unknown filter: " + arg);
        }
    }

    BMPReader reader;
    BMPWriter writer;

    Image image = reader.Read(input_path);

    for (const auto& filter : filters) {
        filter->Apply(image);
    }

    writer.Write(image, output_path);
}