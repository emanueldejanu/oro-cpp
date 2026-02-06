#pragma once
#include "../Common.h"
#include "ClockTemplate.h"

namespace OroCpp {

    /// <summary>
    /// Default clock template with numbers and tick marks
    /// </summary>
    class DefaultTemplate : public ClockTemplate {
    public:
        DefaultTemplate();
        virtual ~DefaultTemplate();

        // ClockTemplate interface
        void RenderFace(Graphics& graphics, RectF bounds) override;
        void RenderHands(Graphics& graphics, RectF bounds, int hour, int minute, int second) override;
        std::wstring GetName() const override;
        std::wstring GetDescription() const override;

    private:
        // Helper methods
        void DrawClockFace(Graphics& graphics, PointF center, REAL radius);
        void DrawTickMarks(Graphics& graphics, PointF center, REAL radius);
        void DrawNumbers(Graphics& graphics, PointF center, REAL radius);
        void DrawHand(Graphics& graphics, PointF center, REAL angle, REAL length, REAL width, Color color);

        // Constants
        static constexpr REAL PI = 3.14159265358979323846f;
        static constexpr REAL HOUR_HAND_LENGTH = 0.5f;
        static constexpr REAL MINUTE_HAND_LENGTH = 0.7f;
        static constexpr REAL SECOND_HAND_LENGTH = 0.8f;
    };

} // namespace OroCpp
