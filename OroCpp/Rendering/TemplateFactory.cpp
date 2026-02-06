#include "TemplateFactory.h"
#include "DefaultTemplate.h"
#include "FancyTemplate.h"

namespace OroCpp {

    TemplateFactory::TemplateFactory() {
        // Register available templates
        templateNames_.push_back(L"Default");
        templateNames_.push_back(L"Fancy");
        // Add more templates here as they are implemented
        // templateNames_.push_back(L"Minimal");
        // templateNames_.push_back(L"Roman");
        // etc.
    }

    TemplateFactory::~TemplateFactory() {
    }

    std::vector<std::wstring> TemplateFactory::GetTemplateNames() const {
        return templateNames_;
    }

    std::unique_ptr<ClockTemplate> TemplateFactory::CreateTemplate(const std::wstring& name) const {
        // Create template based on name
        if (name == L"Default" || name == L"DefaultTemplate") {
            return std::make_unique<DefaultTemplate>();
        }
        else if (name == L"Fancy" || name == L"FancyTemplate") {
            return std::make_unique<FancyTemplate>();
        }

        // Default to Default template if name not recognized
        return std::make_unique<DefaultTemplate>();
    }

    std::wstring TemplateFactory::GetDefaultTemplateName() const {
        return L"Default";
    }

} // namespace OroCpp
