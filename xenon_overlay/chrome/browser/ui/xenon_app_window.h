#ifndef XENON_OVERLAY_CHROME_BROWSER_UI_XENON_APP_WINDOW_H_
#define XENON_OVERLAY_CHROME_BROWSER_UI_XENON_APP_WINDOW_H_

#include "url/gurl.h"

class Profile;

namespace xenon {

// A utility class to launch frameless browser windows (app mode).
// These windows support features like CSS drag regions.
class XenonAppWindow {
 public:
  static void Show(Profile* profile, const GURL& url, int width, int height);
};

}  // namespace xenon

#endif  // XENON_OVERLAY_CHROME_BROWSER_UI_XENON_APP_WINDOW_H_
