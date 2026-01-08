#include "xenon_overlay/chrome/browser/ui/xenon_app_window.h"

#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/ui/browser.h"
#include "chrome/browser/ui/browser_navigator.h"
#include "chrome/browser/ui/browser_navigator_params.h"
#include "chrome/browser/ui/browser_window.h"
#include "ui/base/page_transition_types.h"
#include "ui/display/screen.h"
#include "ui/gfx/geometry/rect.h"

namespace xenon {

// static
void XenonAppWindow::Show(Profile* profile, const GURL& url, int width, int height) {
  std::string app_name = "XenonOverlayApp";
  
  // CreateForApp creates a popup-style window (no tab strip, no standard toolbar).
  Browser::CreateParams params = Browser::CreateParams::CreateForApp(
      app_name, 
      true, // trusted_source: implies we trust this window (e.g. for WebUI)
      gfx::Rect(),
      profile, 
      true // user_gesture
  );

  params.type = Browser::Type::TYPE_APP_POPUP;
  params.initial_show_state = ui::mojom::WindowShowState::kNormal;
  
  Browser* browser = Browser::Create(params);

  // Navigate to the target URL.
  NavigateParams nav_params(browser, url, ui::PAGE_TRANSITION_AUTO_TOPLEVEL);
  nav_params.disposition = WindowOpenDisposition::CURRENT_TAB;
  Navigate(&nav_params);

  // Center window on screen.
  // Note: Simple logic using primary display or display 0,0. 
  // For production, might want 'mouse position' or 'last active window' logic.
  auto* screen = display::Screen::Get();
  if (screen) {
      gfx::Rect work_area = screen->GetDisplayNearestPoint(gfx::Point(0,0)).work_area();
      gfx::Rect bounds(width, height);
      bounds.set_origin(gfx::Point(
          work_area.x() + (work_area.width() - width) / 2,
          work_area.y() + (work_area.height() - height) / 2));
      browser->window()->SetBounds(bounds);
  }

  browser->window()->Show();
}

}  // namespace xenon
