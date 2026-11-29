
#include "image_utils.h"

#include <fstream>
#include <iterator>
#include <stdexcept>

namespace ImageUtils {

    std::vector<unsigned char> readImage(
        const std::string& imagePath
    ) {
        std::ifstream file(imagePath, std::ios::binary);

        if (!file.is_open()) {
            throw std::runtime_error(
                "Cannot open image: " + imagePath
            );
        }

        return std::vector<unsigned char>(
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>()
        );
    }

    std::string encodeBase64(
        const std::vector<unsigned char>& data
    ) {
        static const std::string chars =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789+/";

        std::string result;

        int val = 0;
        int valb = -6;

        for (unsigned char c : data) {
            val = (val << 8) + c;
            valb += 8;

            while (valb >= 0) {
                result.push_back(
                    chars[(val >> valb) & 0x3F]
                );
                valb -= 6;
            }
        }

        if (valb > -6) {
            result.push_back(
                chars[((val << 8) >> (valb + 8)) & 0x3F]
            );
        }

        while (result.size() % 4) {
            result.push_back('=');
        }

        return result;
    }

    std::string imageToBase64(
        const std::string& imagePath
    ) {
        const auto imageData = readImage(imagePath);

        if (imageData.empty()) {
            throw std::runtime_error(
                "Image file is empty"
            );
        }

        return encodeBase64(imageData);
    }

}
