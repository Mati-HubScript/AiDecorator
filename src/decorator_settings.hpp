#pragma once
#include <string>

namespace aidecorator {

enum class DetailLevel {
    Basic,
    Medium,
    High,
    Ultra,
    Custom
};

enum class GenerationMode {
    Adaptive,
    Fixed
};

struct DecoratorSettings {
    std::string provider = "Gemini";
    std::string style = "Glow";
    std::string prompt;
    DetailLevel detail = DetailLevel::Medium;
    GenerationMode mode = GenerationMode::Adaptive;
    bool previewBeforeApply = true;
    bool decorateWholeLevel = false;
};

} // namespace aidecorator
