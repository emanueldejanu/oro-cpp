#include "GdiUtils.h"
#include "../Geometry/CornerShape.h"

namespace OroCpp {

    PathCache::PathCache() {
    }

    PathCache::~PathCache() {
        Clear();
    }

    GraphicsPath* PathCache::GetCornerPath(CornerType corner, REAL size, REAL cornerRadius) {
        // Create key for lookup
        PathKey key;
        key.corner = corner;
        key.size = static_cast<int>(size);
        key.cornerRadius = static_cast<int>(cornerRadius * 100); // Scale for precision

        // Check if path exists in cache
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            return it->second.get();
        }

        // Create new path
        CornerShape cornerShape(corner, cornerRadius);
        auto newPath = std::make_unique<GraphicsPath>();
        cornerShape.GeneratePathScaled(*newPath, size);

        // Store in cache
        GraphicsPath* pathPtr = newPath.get();
        cache_[key] = std::move(newPath);

        return pathPtr;
    }

    void PathCache::Clear() {
        cache_.clear();
    }

} // namespace OroCpp
