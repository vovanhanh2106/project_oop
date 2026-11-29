
#pragma once

#include <string>
#include <vector>

namespace ImageUtils {

    // Đọc ảnh từ file dưới dạng binary
    std::vector<unsigned char> readImage(
        const std::string& imagePath
    );

    // Chuyển dữ liệu ảnh thành Base64
    std::string encodeBase64(
        const std::vector<unsigned char>& data
    );

    // Đọc ảnh và trả về chuỗi Base64
    std::string imageToBase64(
        const std::string& imagePath
    );

}
