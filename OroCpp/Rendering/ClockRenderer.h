#pragma once
#include "../Common.h"

namespace OroCpp {

    class ClockTemplate;

    /// <summary>
    /// Clock renderer - renders analog clock using templates
    /// </summary>
    class ClockRenderer {
    public:
        ClockRenderer(int width, int height);
        ~ClockRenderer();

        /// <summary>
        /// Update current time
        /// </summary>
        void Update();

        /// <summary>
        /// Render clock to graphics context
        /// </summary>
        void Render(Graphics& graphics);

        /// <summary>
        /// Set window size (recreate resources if needed)
        /// </summary>
        void SetSize(int width, int height);

        /// <summary>
        /// Set clock template (takes ownership)
        /// </summary>
        void SetTemplate(std::unique_ptr<ClockTemplate> clockTemplate);

        /// <summary>
        /// Get the current template
        /// </summary>
        ClockTemplate* GetTemplate() const { return template_.get(); }

    private:
        int width_;
        int height_;
        std::unique_ptr<ClockTemplate> template_;

        // Current time
        int hours_;
        int minutes_;
        int seconds_;

        void GetCurrentTime();
    };

} // namespace OroCpp
