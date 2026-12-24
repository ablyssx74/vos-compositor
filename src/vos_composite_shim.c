/*
 * vos_composite_shim: tells hDesktop that the running app_server composites the desktop (vos-compositor package).
 *
 * hDesktop asks is_composited_desktop(); when it answers true, hDesktop makes its dock, app drawer and popups as real
 * transparent windows (flag 0x80000000) drawn with alpha, instead of faking transparency by painting the wallpaper behind
 * them. hDesktop finds this library by itself (/usr/lib/vos-composite/vos_composite_shim.so), or it can be preloaded:
 *     LD_PRELOAD=/usr/lib/vos-composite/vos_composite_shim.so hdesktop        (vos-composite hdesktop does this)
 *
 * True only when the app_server that is RUNNING is the compositing one: it writes its process id to /run/user/<uid>/vos-composite (else /tmp/vos-composite-<uid>)
 * and the answer is true while that process is alive. So a stock app_server (package just
 * installed, not logged in again yet) gives false and hDesktop fakes transparency. Always false with VOS_COMPOSITE=0 or
 * /etc/vos/composite.off. HDESKTOP_FAKE_TRANSPARENCY=1 makes hDesktop ignore the answer.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

bool
is_composited_desktop(void)
{
	const char* env = getenv("VOS_COMPOSITE");
	if (env != NULL && env[0] == '0')
		return false;
	if (access("/etc/vos/composite.off", F_OK) == 0)
		return false;

	char file[96];
	snprintf(file, sizeof(file), "/run/user/%d/vos-composite", (int)getuid());
	FILE* f = fopen(file, "r");
	if (f == NULL) {
		snprintf(file, sizeof(file), "/tmp/vos-composite-%d", (int)getuid());
		f = fopen(file, "r");
	}
	if (f == NULL)
		return false;
	int pid = 0;
	const int got = fscanf(f, "%d", &pid);
	fclose(f);
	if (got != 1 || pid <= 1)
		return false;

	// (not checked by name: janus may run it under its own name)
	return kill(pid, 0) == 0;
}
