#include "decoration_plan.hpp"
#include <cmath>
#include <sstream>

namespace aidecorator {

ValidationResult validatePlan(const DecorationPlan& plan) {
    if (plan.schemaVersion != 1)
        return {false, "Unsupported schemaVersion (expected 1)."};
    if (plan.objects.size() > 5000)
        return {false, "Plan exceeds the 5000-object safety limit."};

    for (std::size_t i = 0; i < plan.objects.size(); ++i) {
        const auto& o = plan.objects[i];
        if (o.objectId <= 0)
            return {false, "Object " + std::to_string(i) + " has an invalid objectId."};

        const double values[] = {o.x, o.y, o.scaleX, o.scaleY, o.rotation};
        for (double value : values) {
            if (!std::isfinite(value))
                return {false, "Object " + std::to_string(i) + " contains NaN or infinity."};
        }

        if (std::abs(o.x) > 1000000.0 || std::abs(o.y) > 1000000.0)
            return {false, "Object " + std::to_string(i) + " is outside coordinate limits."};
        if (o.scaleX <= 0.0 || o.scaleY <= 0.0 ||
            o.scaleX > 100.0 || o.scaleY > 100.0)
            return {false, "Object " + std::to_string(i) + " has an unsafe scale."};
        if (o.colorChannel < 0 || o.colorChannel > 999)
            return {false, "Object " + std::to_string(i) + " has an invalid color channel."};
    }

    return {true, "Plan passed basic validation."};
}

} // namespace aidecorator
