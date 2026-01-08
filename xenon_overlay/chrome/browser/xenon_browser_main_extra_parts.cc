#include "xenon_overlay/chrome/browser/xenon_browser_main_extra_parts.h"

#include "base/logging.h"
#include "chrome/browser/profiles/profile.h"
#include "base/strings/escape.h"
#include "url/gurl.h"
#include "xenon_overlay/chrome/browser/ui/xenon_app_window.h"
#include "xenon_overlay/chrome/browser/ui/xenon_web_dialog.h"
#include "xenon_overlay/chrome/browser/xenon_manager.h"

XenonBrowserMainExtraParts::XenonBrowserMainExtraParts() = default;

XenonBrowserMainExtraParts::~XenonBrowserMainExtraParts() = default;

void XenonBrowserMainExtraParts::PostProfileInit(Profile* profile,
                                                 bool is_initial_profile) {
  // We only care about the initial profile for launching the global service for now.
  // In the future, if the service depends on specific profile data, we might
  // need to revisit this.
  if (!is_initial_profile) {
    return;
  }

  LOG(INFO) << "XenonBrowserMainExtraParts: Initializing XenonManager for profile: " 
            << profile->GetDebugName();
            
  xenon::XenonManager::GetInstance()->EnsureServiceStarted(profile);
  
  // Optional: Trigger a ping to verify connectivity.
  xenon::XenonManager::GetInstance()->Ping(base::BindOnce(
      [](const std::string& response) {
        LOG(INFO) << "Xenon Startup Ping Response: " << response;
      }));

  // === TESTING UI ===
  // Show the app window and web dialog for visual verification.
  // In a real scenario, these would be triggered by user action or specific events.
  
  // 1. Test XenonAppWindow (Frameless)
  // GURL app_url("chrome://version"); 
  // xenon::XenonAppWindow::Show(profile, app_url, 800, 600);

  // 2. Test XenonWebDialog (Dialog)
  std::string html = 
      "<!DOCTYPE html>"
      "<html>"
      "<head>"
      "<style>"
      "body { margin: 0; padding: 0; background: white; font-family: sans-serif; }"
      "#title-bar {"
      "  height: 32px;"
      "  background-color: #dee1e6;"
      "  -webkit-app-region: drag;"
      "  display: flex;"
      "  align-items: center;"
      "  justify-content: space-between;"
      "  padding-left: 10px;"
      "  font-size: 13px;"
      "  color: #333;"
      "}"
      "#title-bar-text { flex: 1; }"
      "#close-btn {"
      "  -webkit-app-region: no-drag;"
      "  width: 46px;"
      "  height: 32px;"
      "  border: none;"
      "  background: transparent;"
      "  cursor: pointer;"
      "  font-size: 16px;"
      "  color: #333;"
      "  display: flex;"
      "  align-items: center;"
      "  justify-content: center;"
      "}"
      "#close-btn:hover { background-color: #e81123; color: white; }"
      "#content { padding: 20px; }"
      "</style>"
      "</head>"
      "<body>"
      "<div id='title-bar'>"
      "  <span id='title-bar-text'>Xenon Test Dialog</span>"
      "  <button id='close-btn' onclick='window.close()'>&#x2715;</button>"
      "</div>"
      "<div id='content'>"
      "  <h1>Hello Xenon</h1>"
      "  <p>This area is draggable via the title bar above.</p>"
      "</div>"
      "</body>"
      "</html>";
  // Encode the HTML content to be safe for a data URL.
  // usage of use_plus=false ensures spaces are encoded as %20, not +.
  std::string encoded_html = base::EscapeQueryParamValue(html, false);
  GURL dialog_url("data:text/html," + encoded_html);
  
  std::u16string title = u"Xenon Test Dialog";
  xenon::XenonWebDialog::Show(profile, dialog_url, 600, 400, title);
}
