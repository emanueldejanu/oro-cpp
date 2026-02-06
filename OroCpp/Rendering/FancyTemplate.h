#pragma once
#include "ClockTemplate.h"

namespace OroCpp {

    /// <summary>
    /// Fancy clock template with decorative elements and Roman numerals
    /// </summary>
    class FancyTemplate : public ClockTemplate {
    public:
        FancyTemplate();
        virtual ~FancyTemplate();

        std::wstring GetName() const override;
        std::wstring GetDescription() const override;

        void RenderFace(Graphics& graphics, RectF bounds) override;
        void RenderHands(Graphics& graphics, RectF bounds, int hour, int minute, int second) override;

    private:
        void DrawDecorativeRim(Graphics& graphics, PointF center, REAL radius);
        void DrawInnerCircle(Graphics& graphics, PointF center, REAL radius);
        void DrawTickMarks(Graphics& graphics, PointF center, REAL radius);
        void DrawRomanNumerals(Graphics& graphics, PointF center, REAL radius);
        void DrawHand(Graphics& graphics, PointF center, REAL angle, REAL length, REAL width, Color color);
        void DrawCenterCap(Graphics& graphics, PointF center);

        std::wstring GetRomanNumeral(int number);
    };

} // namespace OroCpp
