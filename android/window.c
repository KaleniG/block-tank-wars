/* A few changes to QEMU's window, without changing QEMU: this is loaded into it with
 * LD_PRELOAD, and gets in between when QEMU sets up its window with GTK.
 *
 * - The button that closes the window leaves the game properly, so that it can save.
 *   For that, it sends a signal to gamepad.c, which tells the machine (BTW_GAMEPAD).
 * - As soon as the game is being left, the window disappears. The machine still needs a
 *   few seconds to save and turn itself off. gamepad.c sends SIGUSR2 for this.
 * - The title is just the name of the game, and the window starts with the size in
 *   BTW_WINDOW.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void *window;

/* GTK and GLib are already there, QEMU brought them */
static void *from(const char *library, const char *name) {
  void *lib = dlopen(library, RTLD_LAZY | RTLD_NOLOAD);
  return lib ? dlsym(lib, name) : NULL;
}
#define GTK(name) from("libgtk-3.so.0", name)
#define GLIB(name) from("libglib-2.0.so.0", name)

static int give_up(void *unused) {
  (void)unused;
  raise(SIGTERM); /* QEMU then ends in an orderly way */
  return 0;
}

static int leave(void *unused) {
  static int leaving;
  void (*hide)(void *) = GTK("gtk_widget_hide");
  unsigned (*later)(unsigned, int (*)(void *), void *) = GLIB("g_timeout_add_seconds");
  (void)unused;
  if (leaving++) return 1;
  if (hide) hide(window);
  if (later) later(15, give_up, NULL); /* nobody could close it any more */
  return 1;
}

static int close_button(void *widget, void *event, void *unused) {
  const char *gamepad = getenv("BTW_GAMEPAD");
  (void)widget; (void)event; (void)unused;
  if (gamepad && atoi(gamepad) > 1 && kill(atoi(gamepad), SIGUSR1) == 0) leave(NULL);
  return 1;
}

unsigned long g_signal_connect_data(void *object, const char *signal, void (*handler)(void), void *data,
                                    void *destroy, int flags) {
  unsigned long (*real)(void *, const char *, void (*)(void), void *, void *, int) =
      dlsym(RTLD_NEXT, "g_signal_connect_data");
  if (!real) real = from("libgobject-2.0.so.0", "g_signal_connect_data");
  if (!window && !strcmp(signal, "delete-event")) {
    unsigned (*on_signal)(int, int (*)(void *), void *) = GLIB("g_unix_signal_add");
    void (*set_size)(void *, int, int) = GTK("gtk_window_resize");
    const char *size = getenv("BTW_WINDOW");
    int w, h;
    window = object;
    if (on_signal) on_signal(SIGUSR2, leave, NULL);
    if (set_size && size && sscanf(size, "%dx%d", &w, &h) == 2) set_size(window, w, h);
    if (getenv("BTW_GAMEPAD")) handler = (void (*)(void))close_button;
  }
  return real(object, signal, handler, data, destroy, flags);
}

void gtk_window_set_title(void *object, const char *title) {
  void (*real)(void *, const char *) = GTK("gtk_window_set_title");
  if (real) real(object, object == window ? "Block Tank Wars" : title);
}
