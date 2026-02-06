#include "CornerShape.h"
#include "CircleTouch.h"

namespace OroCpp {

    CornerShape::CornerShape(CornerType cornerType, double cornerRadius)
        : cornerType_(cornerType)
        , cornerRadius_(cornerRadius)
    {
    }

    CornerShape::~CornerShape() {
    }

    void CornerShape::GeneratePath(GraphicsPath& path) {
        GenerateTopLeftPath(path);
        ApplyRotationTransform(path, cornerType_);
    }

    void CornerShape::GeneratePathScaled(GraphicsPath& path, REAL size) {
        // Generate in normalized space
        GeneratePath(path);

        // Scale to desired size
        Matrix scaleMatrix;
        scaleMatrix.Scale(size, size);
        path.Transform(&scaleMatrix);
    }

    void CornerShape::GenerateTopLeftPath(GraphicsPath& path) {
        // This generates a top-left quarter-circle corner with rounded edges
        // Coordinates are in 0-1 normalized space
        // size = 1 x 1
        // corner radius = typically 0.1
        //
        // The shape consists of:
        // 1. Three small rounded corners (radius = cornerRadius)
        // 2. One large quarter-circle arc (radius = 2, center at origin)
        //
        // Path order:
        // - Start at touchPointBottomLeft
        // - Arc around bottom-left corner
        // - Line up the left edge
        // - Arc around top-left corner
        // - Line right along top edge
        // - Arc around top-right corner
        // - Large arc back to start (the quarter-circle outer edge)

        REAL r = static_cast<REAL>(cornerRadius_);

        // Calculate touch points where small corners meet the large arc
        // These are points where a circle of radius r touches a circle of radius 2 centered at (0, 0)
        CircleTouch touchPointTopRight(1.0 - r, r, r, 2.0, 2.0);
        CircleTouch touchPointBottomLeft(r, 1.0 - r, r, 2.0, 2.0);

        PointF startPoint = touchPointBottomLeft;

        // Start the figure
        path.StartFigure();

        // Note: GDI+ automatically adds a line from current position to arc start if needed

        // 1. Arc around bottom-left corner (small rounded corner)
        // From touchPointBottomLeft to (0, 1-r)
        // Center: (r, 1-r), radius: r
        {
            REAL cx = r, cy = 1.0f - r;
            REAL startAngle = CalculateAngle(cx, cy, static_cast<REAL>(touchPointBottomLeft.X),
                                            static_cast<REAL>(touchPointBottomLeft.Y));
            REAL endAngle = CalculateAngle(cx, cy, 0.0f, 1.0f - r);
            REAL sweepAngle = endAngle - startAngle;

            // Normalize sweep angle
            if (sweepAngle < 0) sweepAngle += 360.0f;
            if (sweepAngle > 180.0f) sweepAngle -= 360.0f;

            path.AddArc(cx - r, cy - r, 2 * r, 2 * r, startAngle, sweepAngle);
        }

        // 2. Line up the left edge
        // From (0, 1-r) to (0, r)
        path.AddLine(0.0f, 1.0f - r, 0.0f, r);

        // 3. Arc around top-left corner
        // From (0, r) to (r, 0)
        // Center: (r, r), radius: r
        {
            REAL cx = r, cy = r;
            REAL startAngle = CalculateAngle(cx, cy, 0.0f, r);
            REAL endAngle = CalculateAngle(cx, cy, r, 0.0f);
            REAL sweepAngle = endAngle - startAngle;

            // Normalize sweep angle
            if (sweepAngle < 0) sweepAngle += 360.0f;
            if (sweepAngle > 180.0f) sweepAngle -= 360.0f;

            path.AddArc(cx - r, cy - r, 2 * r, 2 * r, startAngle, sweepAngle);
        }

        // 4. Line along the top edge
        // From (r, 0) to (1-r, 0)
        path.AddLine(r, 0.0f, 1.0f - r, 0.0f);

        // 5. Arc around top-right corner
        // From (1-r, 0) to touchPointTopRight
        // Center: (1-r, r), radius: r
        {
            REAL cx = 1.0f - r, cy = r;
            REAL startAngle = CalculateAngle(cx, cy, 1.0f - r, 0.0f);
            REAL endAngle = CalculateAngle(cx, cy, static_cast<REAL>(touchPointTopRight.X),
                                          static_cast<REAL>(touchPointTopRight.Y));
            REAL sweepAngle = endAngle - startAngle;

            // Normalize sweep angle
            if (sweepAngle < 0) sweepAngle += 360.0f;
            if (sweepAngle > 180.0f) sweepAngle -= 360.0f;

            path.AddArc(cx - r, cy - r, 2 * r, 2 * r, startAngle, sweepAngle);
        }

        // 6. Large arc from top-right back to bottom-left (the quarter-circle outer edge)
        // From touchPointTopRight to touchPointBottomLeft
        // This is counterclockwise (sweepAngle negative)
        // Center: (0, 0), radius: 2
        {
            REAL cx = 0.0f, cy = 0.0f;
            REAL radius = 2.0f;
            REAL startAngle = CalculateAngle(cx, cy, static_cast<REAL>(touchPointTopRight.X),
                                            static_cast<REAL>(touchPointTopRight.Y));
            REAL endAngle = CalculateAngle(cx, cy, static_cast<REAL>(touchPointBottomLeft.X),
                                          static_cast<REAL>(touchPointBottomLeft.Y));
            REAL sweepAngle = endAngle - startAngle;

            // For counterclockwise, we need negative sweep
            // But first, normalize the angle difference
            if (sweepAngle > 0) sweepAngle -= 360.0f;

            path.AddArc(cx - radius, cy - radius, 2 * radius, 2 * radius, startAngle, sweepAngle);
        }

        // Close the path
        path.CloseFigure();
    }

    void CornerShape::ApplyRotationTransform(GraphicsPath& path, CornerType corner) {
        // Rotate around center point (0.5, 0.5) in normalized space
        Matrix transform;

        switch (corner) {
            case CornerType::TopLeft:
                // No rotation needed
                break;

            case CornerType::TopRight:
                // Rotate 90 degrees clockwise around (0.5, 0.5)
                transform.Translate(0.5f, 0.5f);
                transform.Rotate(90.0f);
                transform.Translate(-0.5f, -0.5f);
                path.Transform(&transform);
                break;

            case CornerType::BottomRight:
                // Rotate 180 degrees around (0.5, 0.5)
                transform.Translate(0.5f, 0.5f);
                transform.Rotate(180.0f);
                transform.Translate(-0.5f, -0.5f);
                path.Transform(&transform);
                break;

            case CornerType::BottomLeft:
                // Rotate 270 degrees clockwise around (0.5, 0.5)
                transform.Translate(0.5f, 0.5f);
                transform.Rotate(270.0f);
                transform.Translate(-0.5f, -0.5f);
                path.Transform(&transform);
                break;
        }
    }

    REAL CornerShape::CalculateAngle(REAL centerX, REAL centerY, REAL pointX, REAL pointY) {
        // Calculate angle in degrees from center to point
        // 0 degrees = 3 o'clock (positive X axis)
        // 90 degrees = 6 o'clock (positive Y axis)
        REAL dx = pointX - centerX;
        REAL dy = pointY - centerY;
        REAL angleRadians = atan2(dy, dx);
        REAL angleDegrees = angleRadians * 180.0f / 3.14159265f;
        return angleDegrees;
    }

    void CornerShape::AddArcByPoints(GraphicsPath& path, PointF start, PointF end,
                                     REAL radiusX, REAL radiusY, bool clockwise)
    {
        // This is a helper function to add an arc by start/end points
        // For now, this is not used as we calculate angles directly
        // But it could be useful for future enhancements
        UNREFERENCED_PARAMETER(path);
        UNREFERENCED_PARAMETER(start);
        UNREFERENCED_PARAMETER(end);
        UNREFERENCED_PARAMETER(radiusX);
        UNREFERENCED_PARAMETER(radiusY);
        UNREFERENCED_PARAMETER(clockwise);
    }

} // namespace OroCpp
