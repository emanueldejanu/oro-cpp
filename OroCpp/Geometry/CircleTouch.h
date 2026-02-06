#pragma once
#include "../Common.h"

namespace OroCpp {

    /// <summary>
    /// Calculates the location where two circles are touching.
    /// The first circle is fully defined by center (x1, y1) and radius r1.
    /// For the second circle only the center is known.
    /// This class calculates the location of the touch point and the radius of the second circle.
    /// </summary>
    struct CircleTouch {
        /// <summary>
        /// Gets the x coordinate of the touch point between the two circles.
        /// </summary>
        double X;

        /// <summary>
        /// Gets the y coordinate of the touch point between the two circles.
        /// </summary>
        double Y;

        /// <summary>
        /// Gets the radius of the second circle.
        /// </summary>
        double R2;

        /// <summary>
        /// Constructor: Calculate touch point between two circles
        /// </summary>
        /// <param name="x1">X coordinate of first circle center</param>
        /// <param name="y1">Y coordinate of first circle center</param>
        /// <param name="r1">Radius of first circle</param>
        /// <param name="x2">X coordinate of second circle center</param>
        /// <param name="y2">Y coordinate of second circle center</param>
        CircleTouch(double x1, double y1, double r1, double x2, double y2) {
            double D = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));

            R2 = D / 2.0;
            X = (r1 * (x2 - x1)) / D + x1;
            Y = (r1 * (y2 - y1)) / D + y1;
        }

        /// <summary>
        /// Constructor: Calculate touch point using PointF structures
        /// </summary>
        CircleTouch(PointF c1, double r1, PointF c2)
            : CircleTouch(c1.X, c1.Y, r1, c2.X, c2.Y)
        {
        }

        /// <summary>
        /// Convert to PointF
        /// </summary>
        operator PointF() const {
            return PointF(static_cast<REAL>(X), static_cast<REAL>(Y));
        }
    };

} // namespace OroCpp
