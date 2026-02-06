#pragma once
#include "../Common.h"
#include "../Core/CornerType.h"

namespace OroCpp {

    /// <summary>
    /// Generates geometry for corner shapes (quarter-circle with rounded edges)
    /// </summary>
    class CornerShape {
    public:
        CornerShape(CornerType cornerType, double cornerRadius);
        ~CornerShape();

        /// <summary>
        /// Get the corner type
        /// </summary>
        CornerType GetCornerType() const { return cornerType_; }

        /// <summary>
        /// Get the corner radius
        /// </summary>
        double GetCornerRadius() const { return cornerRadius_; }

        /// <summary>
        /// Generate GraphicsPath for this corner shape
        /// Coordinates are in normalized 0-1 space
        /// </summary>
        void GeneratePath(GraphicsPath& path);

        /// <summary>
        /// Generate GraphicsPath scaled to specific size
        /// </summary>
        void GeneratePathScaled(GraphicsPath& path, REAL size);

    private:
        CornerType cornerType_;
        double cornerRadius_;

        void GenerateTopLeftPath(GraphicsPath& path);
        void ApplyRotationTransform(GraphicsPath& path, CornerType corner);

        // Helper to convert point-based arc to angle-based arc for GDI+
        static void AddArcByPoints(GraphicsPath& path, PointF start, PointF end,
                                   REAL radiusX, REAL radiusY, bool clockwise);

        // Helper to calculate angle from point
        static REAL CalculateAngle(REAL centerX, REAL centerY, REAL pointX, REAL pointY);
    };

} // namespace OroCpp
