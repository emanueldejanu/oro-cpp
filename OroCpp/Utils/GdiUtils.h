#pragma once
#include "../Common.h"
#include "../Core/CornerType.h"

namespace OroCpp {

    /// <summary>
    /// RAII wrapper for GDI+ objects to ensure proper cleanup
    /// </summary>
    template<typename T>
    class GdiPtr {
    public:
        explicit GdiPtr(T* ptr = nullptr) : ptr_(ptr) {}

        ~GdiPtr() {
            delete ptr_;
        }

        // Move constructor
        GdiPtr(GdiPtr&& other) noexcept : ptr_(other.ptr_) {
            other.ptr_ = nullptr;
        }

        // Move assignment
        GdiPtr& operator=(GdiPtr&& other) noexcept {
            if (this != &other) {
                delete ptr_;
                ptr_ = other.ptr_;
                other.ptr_ = nullptr;
            }
            return *this;
        }

        // Delete copy constructor and assignment
        GdiPtr(const GdiPtr&) = delete;
        GdiPtr& operator=(const GdiPtr&) = delete;

        T* get() const { return ptr_; }
        T* operator->() const { return ptr_; }
        T& operator*() const { return *ptr_; }

        explicit operator bool() const { return ptr_ != nullptr; }

        T* release() {
            T* temp = ptr_;
            ptr_ = nullptr;
            return temp;
        }

        void reset(T* ptr = nullptr) {
            delete ptr_;
            ptr_ = ptr;
        }

    private:
        T* ptr_;
    };

    /// <summary>
    /// Cache for frequently used GraphicsPath objects
    /// </summary>
    class PathCache {
    public:
        PathCache();
        ~PathCache();

        /// <summary>
        /// Get or create a corner shape path
        /// </summary>
        GraphicsPath* GetCornerPath(CornerType corner, REAL size, REAL cornerRadius);

        /// <summary>
        /// Clear all cached paths
        /// </summary>
        void Clear();

    private:
        struct PathKey {
            CornerType corner;
            int size;
            int cornerRadius;

            bool operator==(const PathKey& other) const {
                return corner == other.corner &&
                       size == other.size &&
                       cornerRadius == other.cornerRadius;
            }
        };

        struct PathKeyHash {
            size_t operator()(const PathKey& key) const {
                return std::hash<int>()(static_cast<int>(key.corner)) ^
                       (std::hash<int>()(key.size) << 1) ^
                       (std::hash<int>()(key.cornerRadius) << 2);
            }
        };

        std::unordered_map<PathKey, std::unique_ptr<GraphicsPath>, PathKeyHash> cache_;
    };

} // namespace OroCpp
