#pragma once
#include "../Common.h"

namespace OroCpp {

    /// <summary>
    /// Abstract base class for clock templates
    /// </summary>
    class ClockTemplate {
    public:
        virtual ~ClockTemplate() = default;

        /// <summary>
        /// Render the clock face (numbers, tick marks, decorations)
        /// </summary>
        virtual void RenderFace(Graphics& graphics, RectF bounds) = 0;

        /// <summary>
        /// Render the clock hands
        /// </summary>
        virtual void RenderHands(Graphics& graphics, RectF bounds, int hour, int minute, int second) = 0;

        /// <summary>
        /// Get template name
        /// </summary>
        virtual std::wstring GetName() const = 0;

        /// <summary>
        /// Get template description
        /// </summary>
        virtual std::wstring GetDescription() const = 0;
    };

} // namespace OroCpp
