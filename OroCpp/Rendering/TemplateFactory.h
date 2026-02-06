#pragma once
#include "../Common.h"
#include "ClockTemplate.h"

namespace OroCpp {

    /// <summary>
    /// Factory for creating and managing clock templates
    /// </summary>
    class TemplateFactory {
    public:
        TemplateFactory();
        ~TemplateFactory();

        /// <summary>
        /// Get all available template names
        /// </summary>
        std::vector<std::wstring> GetTemplateNames() const;

        /// <summary>
        /// Create a template by name
        /// </summary>
        std::unique_ptr<ClockTemplate> CreateTemplate(const std::wstring& name) const;

        /// <summary>
        /// Get the default template name
        /// </summary>
        std::wstring GetDefaultTemplateName() const;

    private:
        std::vector<std::wstring> templateNames_;
    };

} // namespace OroCpp
