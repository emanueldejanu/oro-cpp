#include "ClockRenderer.h"
#include "ClockTemplate.h"
#include "DefaultTemplate.h"

namespace OroCpp {

    ClockRenderer::ClockRenderer(int width, int height)
        : width_(width)
        , height_(height)
        , template_(nullptr)
        , hours_(0)
        , minutes_(0)
        , seconds_(0)
    {
        // Create default template if none provided
        template_ = std::make_unique<DefaultTemplate>();
    }

    ClockRenderer::~ClockRenderer() {
    }

    void ClockRenderer::Update() {
        GetCurrentTime();
    }

    void ClockRenderer::Render(Graphics& graphics) {
        // Set high quality rendering
        graphics.SetSmoothingMode(SmoothingModeAntiAlias);
        graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        graphics.SetTextRenderingHint(TextRenderingHintAntiAlias);

        // Calculate clock bounds (circular area in center)
        RectF bounds(0.0f, 0.0f, static_cast<REAL>(width_), static_cast<REAL>(height_));

        // Use template to render clock
        if (template_) {
            // Render clock face (background, tick marks, numbers)
            template_->RenderFace(graphics, bounds);

            // Render clock hands
            template_->RenderHands(graphics, bounds, hours_, minutes_, seconds_);
        }
    }

    void ClockRenderer::SetSize(int width, int height) {
        width_ = width;
        height_ = height;
    }

    void ClockRenderer::SetTemplate(std::unique_ptr<ClockTemplate> clockTemplate) {
        template_ = std::move(clockTemplate);
    }

    void ClockRenderer::GetCurrentTime() {
        SYSTEMTIME st;
        GetLocalTime(&st);
        hours_ = st.wHour;
        minutes_ = st.wMinute;
        seconds_ = st.wSecond;
    }

} // namespace OroCpp
