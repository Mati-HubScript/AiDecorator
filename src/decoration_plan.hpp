#pragma once
#include <string>
#include <vector>

namespace aidecorator {

struct DecorationObject {
    int objectId = 0;
    double x = 0.0;
    double y = 0.0;
    double scaleX = 1.0;
    double scaleY = 1.0;
    double rotation = 0.0;
    int zOrder = 0;
    int colorChannel = 0;
};

struct DecorationPlan {
    int schemaVersion = 1;
    std::string style;
    std::vector<DecorationObject> objects;
};

struct ValidationResult {
    bool ok = false;
    std::string message;
};

// Safe first-pass validation. A later editor adapter must additionally check
// object IDs against the installed GD version and enforce object-count budgets.
ValidationResult validatePlan(const DecorationPlan& plan);

} // namespace aidecorator
