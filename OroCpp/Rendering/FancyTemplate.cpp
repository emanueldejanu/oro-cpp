#include "FancyTemplate.h"
#include <cmath>

namespace OroCpp {

    FancyTemplate::FancyTemplate() {
    }

    FancyTemplate::~FancyTemplate() {
    }

    std::wstring FancyTemplate::GetName() const {
        return L"Fancy";
    }

    std::wstring FancyTemplate::GetDescription() const {
        return L"Decorative clock with Roman numerals and ornamental rim";
    }

    void FancyTemplate::RenderFace(Graphics& graphics, RectF bounds) {
        // Calculate center and radius
        REAL centerX = bounds.X + bounds.Width / 2.0f;
        REAL centerY = bounds.Y + bounds.Height / 2.0f;
        REAL radius = min(bounds.Width, bounds.Height) / 2.0f * 0.9f;

        PointF center(centerX, centerY);

        // Draw decorative rim
        DrawDecorativeRim(graphics, center, radius);

        // Draw inner circle
        DrawInnerCircle(graphics, center, radius * 0.95f);

        // Draw tick marks
        DrawTickMarks(graphics, center, radius * 0.90f);

        // Draw Roman numerals
        DrawRomanNumerals(graphics, center, radius * 0.75f);
    }

    void FancyTemplate::RenderHands(Graphics& graphics, RectF bounds, int hour, int minute, int second) {
        // Calculate center and radius
        REAL centerX = bounds.X + bounds.Width / 2.0f;
        REAL centerY = bounds.Y + bounds.Height / 2.0f;
        REAL radius = min(bounds.Width, bounds.Height) / 2.0f * 0.9f;

        PointF center(centerX, centerY);

        // Calculate angles (0 degrees = 12 o'clock, clockwise)
        // Subtract 90 to convert from 3 o'clock origin to 12 o'clock origin
        REAL hourAngle = ((hour % 12) + minute / 60.0f) * 30.0f - 90.0f;
        REAL minuteAngle = minute * 6.0f - 90.0f;
        REAL secondAngle = second * 6.0f - 90.0f;

        // Draw hands (back to front: hour, minute, second)
        DrawHand(graphics, center, hourAngle, radius * 0.50f, 6.0f, Color(255, 40, 40, 40));
        DrawHand(graphics, center, minuteAngle, radius * 0.70f, 4.0f, Color(255, 60, 60, 60));
        DrawHand(graphics, center, secondAngle, radius * 0.80f, 2.0f, Color(255, 200, 50, 50));

        // Draw center cap
        DrawCenterCap(graphics, center);
    }

    void FancyTemplate::DrawDecorativeRim(Graphics& graphics, PointF center, REAL radius) {
        // Draw outer gold rim
        Pen outerPen(Color(255, 218, 165, 32), 4.0f); // Gold
        graphics.DrawEllipse(&outerPen,
            center.X - radius, center.Y - radius,
            radius * 2, radius * 2);

        // Draw inner rim shadow
        Pen innerPen(Color(180, 139, 90, 43), 2.0f); // Dark gold
        REAL innerRadius = radius - 5.0f;
        graphics.DrawEllipse(&innerPen,
            center.X - innerRadius, center.Y - innerRadius,
            innerRadius * 2, innerRadius * 2);
    }

    void FancyTemplate::DrawInnerCircle(Graphics& graphics, PointF center, REAL radius) {
        // Draw gradient background
        // Create a radial gradient effect using concentric circles
        for (int i = 0; i < 20; i++) {
            REAL r = radius * (1.0f - i * 0.05f);
            int alpha = 255 - i * 10;
            if (alpha < 50) alpha = 50;

            SolidBrush brush(Color(alpha, 245, 245, 240)); // Ivory
            graphics.FillEllipse(&brush,
                center.X - r, center.Y - r,
                r * 2, r * 2);
        }

        // Draw inner circle border
        Pen borderPen(Color(255, 160, 160, 160), 2.0f);
        graphics.DrawEllipse(&borderPen,
            center.X - radius, center.Y - radius,
            radius * 2, radius * 2);
    }

    void FancyTemplate::DrawTickMarks(Graphics& graphics, PointF center, REAL radius) {
        // Draw tick marks for each hour (12 major ticks)
        for (int i = 0; i < 12; i++) {
            REAL angle = i * 30.0f * 3.14159265f / 180.0f;

            // Major tick marks (thicker and longer)
            REAL outerX = center.X + radius * cos(angle);
            REAL outerY = center.Y + radius * sin(angle);
            REAL innerX = center.X + (radius - 12.0f) * cos(angle);
            REAL innerY = center.Y + (radius - 12.0f) * sin(angle);

            Pen tickPen(Color(255, 100, 100, 100), 3.0f);
            graphics.DrawLine(&tickPen, outerX, outerY, innerX, innerY);
        }

        // Draw minor tick marks (60 total, but skip the major ones)
        for (int i = 0; i < 60; i++) {
            if (i % 5 == 0) continue; // Skip major ticks

            REAL angle = i * 6.0f * 3.14159265f / 180.0f;

            REAL outerX = center.X + radius * cos(angle);
            REAL outerY = center.Y + radius * sin(angle);
            REAL innerX = center.X + (radius - 6.0f) * cos(angle);
            REAL innerY = center.Y + (radius - 6.0f) * sin(angle);

            Pen tickPen(Color(180, 120, 120, 120), 1.0f);
            graphics.DrawLine(&tickPen, outerX, outerY, innerX, innerY);
        }
    }

    void FancyTemplate::DrawRomanNumerals(Graphics& graphics, PointF center, REAL radius) {
        // Set up font
        FontFamily fontFamily(L"Times New Roman");
        Font font(&fontFamily, 18, FontStyleBold, UnitPixel);
        SolidBrush brush(Color(255, 40, 40, 40));

        StringFormat format;
        format.SetAlignment(StringAlignmentCenter);
        format.SetLineAlignment(StringAlignmentCenter);

        // Draw Roman numerals
        for (int i = 1; i <= 12; i++) {
            REAL angle = (i * 30.0f - 90.0f) * 3.14159265f / 180.0f;

            REAL x = center.X + radius * cos(angle);
            REAL y = center.Y + radius * sin(angle);

            std::wstring numeral = GetRomanNumeral(i);

            RectF layoutRect(x - 20, y - 20, 40, 40);
            graphics.DrawString(numeral.c_str(), -1, &font, layoutRect, &format, &brush);
        }
    }

    void FancyTemplate::DrawHand(Graphics& graphics, PointF center, REAL angle, REAL length, REAL width, Color color) {
        // Convert angle to radians
        REAL angleRad = angle * 3.14159265f / 180.0f;

        // Calculate end point
        REAL endX = center.X + length * cos(angleRad);
        REAL endY = center.Y + length * sin(angleRad);

        // Draw hand with rounded cap
        Pen pen(color, width);
        pen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);

        graphics.DrawLine(&pen, center.X, center.Y, endX, endY);

        // Draw a subtle tail for the hour and minute hands
        if (width >= 4.0f) {
            REAL tailLength = length * 0.2f;
            REAL tailX = center.X - tailLength * cos(angleRad);
            REAL tailY = center.Y - tailLength * sin(angleRad);

            Pen tailPen(Color(color.GetA() / 2, color.GetR(), color.GetG(), color.GetB()), width * 0.6f);
            tailPen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
            graphics.DrawLine(&tailPen, center.X, center.Y, tailX, tailY);
        }
    }

    void FancyTemplate::DrawCenterCap(Graphics& graphics, PointF center) {
        // Draw outer cap
        SolidBrush outerBrush(Color(255, 218, 165, 32)); // Gold
        REAL outerRadius = 8.0f;
        graphics.FillEllipse(&outerBrush,
            center.X - outerRadius, center.Y - outerRadius,
            outerRadius * 2, outerRadius * 2);

        // Draw inner cap
        SolidBrush innerBrush(Color(255, 40, 40, 40));
        REAL innerRadius = 5.0f;
        graphics.FillEllipse(&innerBrush,
            center.X - innerRadius, center.Y - innerRadius,
            innerRadius * 2, innerRadius * 2);

        // Draw highlight
        SolidBrush highlightBrush(Color(100, 255, 255, 255));
        REAL highlightRadius = 3.0f;
        graphics.FillEllipse(&highlightBrush,
            center.X - highlightRadius, center.Y - highlightRadius - 1.0f,
            highlightRadius * 2, highlightRadius * 2);
    }

    std::wstring FancyTemplate::GetRomanNumeral(int number) {
        switch (number) {
            case 1: return L"I";
            case 2: return L"II";
            case 3: return L"III";
            case 4: return L"IV";
            case 5: return L"V";
            case 6: return L"VI";
            case 7: return L"VII";
            case 8: return L"VIII";
            case 9: return L"IX";
            case 10: return L"X";
            case 11: return L"XI";
            case 12: return L"XII";
            default: return L"";
        }
    }

} // namespace OroCpp
