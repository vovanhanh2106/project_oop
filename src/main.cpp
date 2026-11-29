
#include <iostream>
#include <string>
#include <memory>
#include <cstdlib>
#include <stdexcept>
#include "tools/tool_factory.h"
#include "tools/register_default_tools.h"
#include <vector>

#include <limits>
#include <windows.h>
#include "environment/native_environment.h"
#include "environment/sandbox_environment.h"
#include "client/llm_client.h"
#include "client/ollama_client.h"
#include "client/remote_llm_client.h"

#include "agent/agent_loop.h"
#include "agent/skill_loader.h"
#include "agent/loop_detector.h"
#include "tools/datetime_tool.h"
#include "tools/tool_registry.h"
#include "tools/calculator_tool.h"
#include "tools/file_tool.h"
#include "tools/exec_tool.h"
#include "tools/web_search_tool.h"
#include "tools/memory_tool.h"
#include "tools/git_tool.h"
#include "tools/json_tool.h"

void configureToolPermissions(ToolRegistry& registry) {
    const std::vector<std::string> toolNames = {
        "calculator",
        "file",
        "web_search",
        "memory",
        "exec",
        "datetime",
        "git",
        "json"
    };

    const std::vector<std::string> displayNames = {
        "Calculator",
        "File",
        "Web Search",
        "Memory",
        "Exec",
        "Date & Time",
        "Git",
        "JSON"
    };

    // Ban đầu cho phép tất cả tool.
    for (const auto& name : toolNames) {
        registry.allowTool(name);
    }

    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "       AI AGENT - TOOL PERMISSIONS\n";
        std::cout << "========================================\n\n";

        for (size_t i = 0; i < toolNames.size(); ++i) {
            std::cout << "[" << i + 1 << "] "
                      << displayNames[i] << "\t["
                      << (registry.isAllowed(toolNames[i])
                              ? "ENABLED"
                              : "DISABLED")
                      << "]\n";
        }

        std::cout << "\nEnter tool number to toggle.\n";
        std::cout << "Enter 0 to finish configuration.\n";
        std::cout << "\nYour choice: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice < 1 ||
            choice > static_cast<int>(toolNames.size())) {
            std::cout << "Invalid tool number.\n";
            continue;
        }

        const std::string& selected =
            toolNames[choice - 1];

        if (registry.isAllowed(selected)) {
            registry.denyTool(selected);
            std::cout << displayNames[choice - 1]
                      << " is now DISABLED.\n";
        } else {
            registry.allowTool(selected);
            std::cout << displayNames[choice - 1]
                      << " is now ENABLED.\n";
        }
    }

    std::cout << "\nPermission configuration completed.\n";
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    try {
        // 1. Chọn LLM Client
        std::unique_ptr<LLMClient> llm;

        const char* modeEnv = std::getenv("AGENT_MODE");
        std::string mode = modeEnv ? modeEnv : "local";

        if (mode == "remote") {
            const char* url = std::getenv("AGENT_REMOTE_URL");
            const char* token = std::getenv("AGENT_API_TOKEN");

            if (!url || !token) {
                throw std::runtime_error(
                    "Missing AGENT_REMOTE_URL or AGENT_API_TOKEN"
                );
            }

            llm = std::make_unique<RemoteLLMClient>(
                url,
                "gemma3:4b",
                token,
                0.2,
                512
            );

            std::cout << "Using Remote LLM (Google Colab)\n";
        }
        else if (mode == "local") {
            llm = std::make_unique<OllamaClient>(
                "http://localhost:11434",
                "gemma3:4b",
                0.2,
                512
            );

            std::cout << "Using Local LLM (Ollama)\n";
        }
        else {
            throw std::runtime_error(
                "Invalid AGENT_MODE. Use local or remote."
            );
        }
        // 2. Khởi tạo Environment
std::unique_ptr<Environment> environment;

const char* envMode = std::getenv("AGENT_ENV");
std::string environmentMode = envMode ? envMode : "native";

if (environmentMode == "native") {
    environment = std::make_unique<NativeEnvironment>("workspace");

    std::cout << "Using Native Environment\n";
}
else if (environmentMode == "sandbox") {
    environment = std::make_unique<SandboxEnvironment>("sandbox_workspace");

    std::cout << "Using Sandbox Environment\n";
}
else {
    throw std::runtime_error(
        "Invalid AGENT_ENV. Use native or sandbox."
    );
}
        // 2. Đăng ký các tool
        // 1. Tạo Factory
ToolFactory toolFactory;

// 2. Đăng ký cách tạo 8 loại Tool
registerDefaultTools(
    toolFactory,
    *environment,
    "agent_memory.db"
);

// 3. Tạo Registry để quản lý các Tool
ToolRegistry toolRegistry;

// 4. Danh sách Tool cần khởi tạo
const std::vector<std::string> toolNames = {
    "calculator",
    "file",
    "web_search",
    "memory",
    "exec",
    "datetime",
    "git",
    "json"
};

// 5. Factory tạo Tool, Registry tiếp nhận và quản lý
for (const auto& name : toolNames) {
    toolRegistry.registerTool(
        toolFactory.createTool(name)
    );
}

// 6. Cấu hình quyền sử dụng Tool
configureToolPermissions(toolRegistry);
        // 3. Khởi tạo skills và loop detector
        SkillLoader skillLoader("skills");
skillLoader.loadSkills();

LoopDetector loopDetector(3, 5);
        

        // 4. Khởi tạo AgentLoop
        AgentLoop agent(
            *llm,
            toolRegistry,
            skillLoader,
            loopDetector,
            8
        );

        // 5. Vòng lặp nhập câu hỏi
        std::string input;

while (true) {
    std::cout << "\nYou: ";

    if (!std::getline(std::cin, input)) break;
    if (input == "exit") break;
    if (input.empty()) continue;

    try {
        std::string response;

        if (input == "/image") {
            std::string imagePath;
            std::string prompt;

            std::cout << "Image path: ";
            std::getline(std::cin, imagePath);

            std::cout << "Prompt: ";
            std::getline(std::cin, prompt);

            if (imagePath.empty() || prompt.empty()) {
                std::cout << "Image path and prompt cannot be empty.\n";
                continue;
            }

            response = agent.run(
                prompt,
                std::vector<std::string>{imagePath}
            );
        }
        else {
            response = agent.run(input);
        }

        std::cout << "Agent: " << response << '\n';
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
}
    }
    catch (const std::exception& e) {
        std::cerr << "Startup error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
