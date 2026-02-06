#include "DefaultTemplate.h"

namespace OroCpp {

    DefaultTemplate::DefaultTemplate() {
    }

    DefaultTemplate::~DefaultTemplate() {
    }

    std::wstring DefaultTemplate::GetName() const {
        return L"Default";
    }

    std::wstring DefaultTemplate::GetDescription() const {
        return L"Classic analog clock with numbers and tick marks";
    }

    void DefaultTemplate::RenderFace(Graphics& graphics, RectF bounds) {
        // Calculate center and radius
        PointF center(bounds.Width / 2.0f, bounds.Height / 2.0f);
        REAL diameter = min(bounds.Width, bounds.Height) * 0.9f;
        REAL radius = diameter / 2.0f;

        // Draw clock face
        DrawClockFace(graphics, center, radius);

        // Draw tick marks
        DrawTickMarks(graphics, center, radius);

        // Draw numbers
        DrawNumbers(graphics, center, radius);
    }

    void DefaultTemplate::RenderHands(Graphics& graphics, RectF bounds, int hour, int minute, int second) {
        // Calculate center and radius
        PointF center(bounds.Width / 2.0f, bounds.Height / 2.0f);
        REAL diameter = min(bounds.Width, bounds.Height) * 0.9f;
        REAL radius = diameter / 2.0f;

        // Calculate angles (0 degrees = 12 o'clock, clockwise)
        REAL hourAngle = ((hour % 12) + minute / 60.0f) * 30.0f;
        REAL minuteAngle = minute * 6.0f;
        REAL secondAngle = second * 6.0f;

        // Draw hour hand (shortest, thickest)
        DrawHand(graphics, center, hourAngle,
                 radius * HOUR_HAND_LENGTH, 6.0f, Color(255, 0, 0, 0));

        // Draw minute hand (medium length and width)
        DrawHand(graphics, center, minuteAngle,
                 radius * MINUTE_HAND_LENGTH, 4.0f, Color(255, 0, 0, 0));

        // Draw second hand (longest, thinnest, red)
        DrawHand(graphics, center, secondAngle,
                 radius * SECOND_HAND_LENGTH, 2.0f, Color(255, 220, 20, 20));

        // Draw center dot
        REAL dotRadius = 8.0f;
        SolidBrush centerBrush(Color(255, 0, 0, 0));
        graphics.FillEllipse(&centerBrush,
            center.X - dotRadius, center.Y - dotRadius,
            dotRadius * 2, dotRadius * 2);
    }

    void DefaultTemplate::DrawClockFace(Graphics& graphics, PointF center, REAL radius) {
        // Draw white background circle
        SolidBrush backgroundBrush(Color(255, 255, 255, 255));
        graphics.FillEllipse(&backgroundBrush,
            center.X - radius, center.Y - radius,
            radius * 2, radius * 2);

        // Draw border
        Pen borderPen(Color(255, 40, 40, 40), 3.0f);
        graphics.DrawEllipse(&borderPen,
            center.X - radius, center.Y - radius,
            radius * 2, radius * 2);
    }

    void DefaultTemplate::DrawTickMarks(Graphics& graphics, PointF center, REAL radius) {
        for (int i = 0; i < 60; i++) {
            REAL angle = i * 6.0f; // 6 degrees per tick
            REAL angleRad = (angle - 90.0f) * PI / 180.0f; // -90 to start at 12 o'clock

            bool isHourMark = (i % 5 == 0);
            REAL tickLength = isHourMark ? 15.0f : 8.0f;
            REAL tickWidth = isHourMark ? 3.0f : 1.5f;

            // Calculate inner and outer points
            REAL outerRadius = radius - 5.0f;
            REAL innerRadius = outerRadius - tickLength;

            PointF outer(
                center.X + cos(angleRad) * outerRadius,
                center.Y + sin(angleRad) * outerRadius
            );

            PointF inner(
                center.X + cos(angleRad) * innerRadius,
                center.Y + sin(angleRad) * innerRadius
            );

            // Draw tick mark
            Pen tickPen(Color(255, 0, 0, 0), tickWidth);
            tickPen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
            graphics.DrawLine(&tickPen, inner, outer);
        }
    }

    void DefaultTemplate::DrawNumbers(Graphics& graphics, PointF center, REAL radius) {
        // Set up font
        FontFamily fontFamily(L"Arial");
        Font font(&fontFamily, radius * 0.2f, FontStyleBold, UnitPixel);
        SolidBrush textBrush(Color(255, 0, 0, 0));

        StringFormat format;
        format.SetAlignment(StringAlignmentCenter);
        format.SetLineAlignment(StringAlignmentCenter);

        // Draw numbers 1-12
        for (int i = 1; i <= 12; i++) {
            REAL angle = (i * 30.0f - 90.0f) * PI / 180.0f; // 30 degrees per hour
            REAL numberRadius = radius * 0.72f;

            PointF position(
                center.X + cos(angle) * numberRadius,
                center.Y + sin(angle) * numberRadius
            );

            // Convert number to string
            wchar_t numberStr[3];
            swprintf_s(numberStr, L"%d", i);

            // Calculate bounding rectangle for text
            RectF textRect(
                position.X - radius * 0.15f,
                position.Y - radius * 0.15f,
                radius * 0.3f,
                radius * 0.3f
            );

            graphics.DrawString(numberStr, -1, &font, textRect, &format, &textBrush);
        }
    }

    void DefaultTemplate::DrawHand(Graphics& graphics, PointF center, REAL angle,
                                    REAL length, REAL width, Color color) {
        // Convert angle to radians (subtract 90 to start at 12 o'clock)
        REAL angleRad = (angle - 90.0f) * PI / 180.0f;

        // Calculate end point
        PointF end(
            center.X + cos(angleRad) * length,
            center.Y + sin(angleRad) * length
        );

        // Draw hand
        Pen handPen(color, width);
        handPen.SetLineCap(LineCapRound, LineCapRound, DashCapRound);
        graphics.DrawLine(&handPen, center, end);
    }

} // namespace OroCpp
