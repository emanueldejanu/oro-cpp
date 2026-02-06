#pragma once
#include "../Common.h"
#include "../Core/CornerType.h"

namespace OroCpp {

    class PathCache;

    /// <summary>
    /// Corner resize grip control (bottom-right corner)
    /// </summary>
    class CornerThumb {
    public:
        CornerThumb(int size, PathCache* pathCache = nullptr);
        ~CornerThumb();

        /// <summary>
        /// Render the resize grip
        /// </summary>
        void Render(Graphics& graphics);

        /// <summary>
        /// Hit test - check if point is inside grip
        /// </summary>
        bool HitTest(POINT pt) const;

        /// <summary>
        /// Set hover state
        /// </summary>
        void SetHovered(bool hovered);

        /// <summary>
        /// Set position and size
        /// </summary>
        void SetBounds(int x, int y, int size);

    private:
        int x_;
        int y_;
        int size_;
        bool hovered_;
        PathCache* pathCache_;
    };

} // namespace OroCpp
