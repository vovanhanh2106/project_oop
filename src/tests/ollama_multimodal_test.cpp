
#include "client/ollama_client.h"
#include "utils/image_utils.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            std::cerr
                << "Usage: OllamaMultimodalTest <image_path>\n";
            return 1;
        }

        const std::string imagePath = argv[1];

        // 1. Đọc ảnh và chuyển thành Base64
        std::cout << "[1] Reading and encoding image...\n";

        const std::string base64Image =
            ImageUtils::imageToBase64(imagePath);

        std::cout
            << "Base64 size: "
            << base64Image.size()
            << " characters\n";

        // 2. Khởi tạo OllamaClient
        std::cout << "[2] Connecting to Ollama...\n";

        OllamaClient client(
            "http://localhost:11434",
            "gemma3:4b",
            0.2,
            512
        );

        // 3. Tạo message có ảnh
        Message message{
            "user",
            "Describe this image in detail. "
            "What objects can you see?",
            {base64Image}
        };

        std::vector<Message> messages;
        messages.push_back(message);

        // 4. Gửi request
        std::cout << "[3] Sending multimodal request...\n";

        LLMResponse response = client.chat(messages);

        if (response.content.empty()) {
            throw std::runtime_error(
                "Ollama returned an empty response"
            );
        }

        // 5. Hiển thị kết quả
        std::cout << "\n========== MODEL RESPONSE ==========\n";
        std::cout << response.content << "\n";

        std::cout << "\n========== TOKEN USAGE =============\n";

        std::cout
            << "Prompt tokens: "
            << response.promptTokens << "\n";

        std::cout
            << "Completion tokens: "
            << response.completionTokens << "\n";

        std::cout
            << "Total tokens: "
            << response.totalTokens() << "\n";

        std::cout << "\nMULTIMODAL TEST PASSED!\n";

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr
            << "\nMULTIMODAL TEST FAILED: "
            << e.what() << "\n";

        return 1;
    }
}
