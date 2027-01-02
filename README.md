Unofficial V\OS Compositor (package: vos-compositor) -- prototype compositing app_server for V\OS
=================================================================================================

WARNING: 0.1.0-1 can make the desktop very slow (slow mouse, high CPU) and crash app_server on real
hardware. Upgrade to 0.1.0-2 or later. If you are stuck on 0.1.0-1: vos-composite off, or remove the package.

What it is
  An app_server (the stock one from the same source tree plus the "layer window" patch) in which a window made
  with the flag 0x80000000 (B_TRANSPARENT_WINDOW, no border) draws into its own bitmap with alpha. The screen
  compositor blends it over the desktop; clear pixels let mouse clicks through. hDesktop uses this for a real
  transparent dock, app drawer, tooltips; SnakeTracker 1.0.102-35 or newer uses it for its menus and the Deskbar's
  rounded corners. A window may also take the flag after it was made. Screenshots include these windows.
  From 0.1.0-17 a window with a tab and border may take the flag too: its content is see-through, the tab and border
  stay solid. Terminology 1.14.0-3 (with efl-vitruvian 1.28.99-4) uses this. Such a window gets no drag effects.

Effects
  Appearance has an Effects tab with three effects, all off until you tick them. The triangle beside each one folds
  out its adjustments; a change counts the next time the effect runs.
    See-through windows while dragging   the window is translucent while you move it, and what moves inside it (a
                                         video, for example) goes on moving. Adjust: opacity.
    Wobbly windows                       the window bends like jelly as you drag it. Adjust: stiffness, wobbliness.
    Magic lamp minimize                  a minimized window pours into the dock or the Deskbar, and out again when
                                         restored. Adjust: speed, width of the funnel's end. With hDesktop 1.4.37-39
                                         or newer it pours into the program's own icon.
  From 0.1.0-20 they also act on programs that draw straight to the screen, such as GLTeapot, and on see-through
  windows such as Terminology's. A window partly covered by another minimizes without the lamp. The effects are
  drawn by the processor, not the graphics card.

Install
  Regular V\OS:     sudo apt install ./vos-compositor_VERSION_amd64.deb      (the stock file is kept as
                                                                              /system/servers/app_server.vos-stock)
  Stateless V\OS:   sudo vos-bundle install vos-compositor_VERSION_amd64.deb (or install it with the Package Manager)
  Then log out and in again (or reboot).

Use
  vos-composite status      which app_server is installed / running
  vos-composite hdesktop    restart hDesktop with the shim that tells it the desktop composites
  sudo vos-composite off    behave like the stock app_server (log in again);  sudo vos-composite on  to undo

Remove (back to the stock app_server)
  Regular:   sudo apt remove vos-compositor      (the diversion is removed, the stock file returns)
  Stateless: sudo vos-bundle remove vos-compositor
  then log out and in again.

If the desktop does not start
  Regular: from a text console (Ctrl+Alt+F3) run: sudo apt remove vos-compositor
  Stateless: boot the entry with vos.no-bundles, then: sudo vos-bundle remove vos-compositor

Limits
  From 0.1.0-13 it needs V\OS with vos-abi-2 (Stateless r61 or newer); 0.1.0-13 itself was tested in a QEMU VM only.
  0.1.0-14 fixes two app_server crashes while dragging windows with an effect on; tested in a QEMU VM only.
  0.1.0-15: a program may have its window dragged by its own title bar as if by the tab, with the effects (HaiWay
  needs its matching update for this); tested in a QEMU VM only.
  0.1.0-16: the windows are blended by up to 8 processor cores, for lighter dragging of large windows with effects;
  tested in a QEMU VM and on NVIDIA hardware.
  0.1.0-17: see-through content in windows with a tab; a window partly off screen is no longer cut off while it is
  dragged see-through; tested in a QEMU VM and on the author's system.
  0.1.0-18: hDesktop (1.4.37-44 or newer) shows live window previews, also of covered and minimized windows and of
  windows on other workspaces; tested in a QEMU VM and on the author's system.
  0.1.0-19: a minimized window that is expensive to draw (a browser) no longer makes the desktop sluggish while its
  preview is shown; tested in a QEMU VM and on the author's system.
  0.1.0-20: the effects also act on GLTeapot and on see-through windows such as Terminology's; tested in a QEMU VM and
  on the author's system.
  0.1.0-21: no more wallpaper twinkling through the Deskbar (pixels under translucent lines in see-through windows are
  opaque again); tested in a QEMU VM and on the author's system.
  0.1.0-22: dragging a large window with see-through or wobbly windows on no longer lags behind the mouse; tested on
  the author's system.
  Prototype. Tested in a QEMU VM and on real hardware (NVIDIA, two monitors). Not tested: rotated panels. For Debian trixie only: the forky (`testing`) images have other libraries, and the package refuses to install there. After an
  image/system upgrade the installed
  app_server may no longer match the system's libbe: install the vos-compositor built for that version (or remove it).
  hDesktop 1.4.37-36 or newer finds the compositor by itself; older ones need: vos-composite hdesktop

Source and build
  patches/app_server-layer-windows.patch   the change to app_server and Appearance (Vitruvian branch image-267-merge, 22772af3):
                                           layer windows, compositing in the DRM screen path, click-through, cursor blend, the
                                           effects and the Effects tab. The new files (LayerWindow, LayerMesh, Effects,
                                           EffectsSettingsView) are part of the patch.
  src/vos_composite_shim.c                 the hDesktop shim (gcc -shared -fPIC -O2 -o vos_composite_shim.so src/vos_composite_shim.c)
  tests/                                   test clients (transtest, transcolor) and the QEMU click/drag helper used for the VM tests
  build-deb.sh VERSION APP_SERVER SHIM APPEARANCE OUTDIR   makes the package (needs dpkg-deb; run on a V\OS build host)
  The app_server binary is built from the patched Vitruvian tree; the patch is a prototype and has not been proposed upstream.

Performance log (optional)
  Turn it on with:  sudo touch /etc/vos/composite.log   (or VOS_COMPOSITE_LOG=1 for app_server), log in again.
  While the desktop is busy, app_server writes one line every 10 s to the journal, for example
    [composite] stats 10s: blend 51/s avg 470us max 1448us slow(>4ms) 0 | px/blend avg 170812 | cursor 47/s avg 15us ...
  Read it with:  journalctl -b | grep "composite\] stats"
  blend = one pass blending the layers over the desktop; px/blend = pixels it wrote; cursor = soft-cursor blends;
  invalidations = layer windows asking for a redraw (avg size in pixels); store reallocs = layer bitmaps made again
  because a transparent window changed size; rss = app_server memory. Turn it off: sudo rm /etc/vos/composite.log

hDesktop detection
  hDesktop asks the installed shim (/usr/lib/vos-composite/vos_composite_shim.so) whether the running app_server is the
  compositing one (it writes its process id to /run/user/<uid>/vos-composite). Newer hDesktop does this by itself;
  older ones need: vos-composite hdesktop
