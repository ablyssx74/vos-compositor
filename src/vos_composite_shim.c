/*
 * vos_composite_shim: tells hDesktop that app_server composites the desktop (vos-compositor package).
 *
 * hDesktop looks up is_composited_desktop() by name with dlsym(RTLD_DEFAULT, ...) and, when it answers true, makes its dock,
 * app drawer and popups as real transparent windows (flag 0x80000000) drawn with alpha, instead of faking transparency by
 * painting the wallpaper behind them. Load it for hDesktop only (vos-composite hdesktop does this):
 *
 *     LD_PRELOAD=/usr/lib/vos-composite/vos_composite_shim.so hdesktop
 *
 * True unless the same switch as the compositing app_server is off: VOS_COMPOSITE=0, or /etc/vos/composite.off exists.
 * It does NOT ask app_server: with the stock app_server running, hDesktop's transparent windows would show as opaque ones.
 * Set HDESKTOP_FAKE_TRANSPARENCY=1 to make hDesktop ignore the answer.
 */
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>

bool
is_composited_desktop(void)
{
	const char* env = getenv("VOS_COMPOSITE");
	if (env != NULL && env[0] == '0')
		return false;
	return access("/etc/vos/composite.off", F_OK) != 0;
}
