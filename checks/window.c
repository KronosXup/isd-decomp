// Test-only X11 driver. It is only run against our isolated Xvfb desktop.
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/XTest.h>
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static Display *display;
static const char title[] = "ILLUSION - Super Dimension.  Ver1.30";

static Window find_game(Window window, unsigned depth) {
    XWindowAttributes attr;
    char *label = NULL;
    if (!XGetWindowAttributes(display, window, &attr))
        return None;
    if (attr.map_state == IsViewable && XFetchName(display, window, &label) && label) {
        int ok = strstr(label, title) != NULL && attr.width >= 640 && attr.height >= 480;
        XFree(label);
        if (ok)
            return window;
    }
    if (!depth)
        return None;
    Window root, parent, *list = NULL;
    unsigned count = 0;
    Window game = None;
    if (XQueryTree(display, window, &root, &parent, &list, &count)) {
        for (unsigned i = 0; i < count && !game; ++i)
            game = find_game(list[i], depth - 1);
        if (list)
            XFree(list);
    }
    return game;
}

static int capture(Window window, const char *name) {
    XWindowAttributes a;
    if (!XGetWindowAttributes(display, window, &a))
        return 0;
    if (!((a.width == 644 && a.height == 484) || (a.width == 640 && a.height == 480)))
        return 0;
    XImage *frame = XGetImage(display, window, (a.width - 640) / 2, (a.height - 480) / 2,
                              640, 480, AllPlanes, ZPixmap);
    if (!frame)
        return 0;
    unsigned char *rgb = malloc(640*480*3);
    if (!rgb) {
        XDestroyImage(frame);
        return 0;
    }
    int different = 0;
    unsigned long bg = XGetPixel(frame, 0, 0);
    for (int y = 0; y < 480; ++y) {
        for (int x = 0; x < 640; ++x) {
            unsigned long pix = XGetPixel(frame, x, y);
            unsigned char *b = rgb + (y*640+x)*3;
            different += pix != bg;
            b[0] = pix >> 16;
            b[1] = pix >> 8;
            b[2] = pix;
        }
    }
    char file[128];
    snprintf(file, sizeof(file), "/screens/%s.png", name);
    png_image out = {0};
    out.version = PNG_IMAGE_VERSION;
    out.width = 640;
    out.height = 480;
    out.format = PNG_FORMAT_RGB;
    int ok = different > 4000 && png_image_write_to_file(&out, file, 0, rgb, 0, NULL);
    free(rgb);
    XDestroyImage(frame);
    return ok;
}

int main(int argc, char **argv) {
    if (argc < 2 || !(display = XOpenDisplay(NULL)))
        return 1;
    Window w = None;
    for (int i = 0; i < 120 && !w; ++i) {
        usleep(100000);
        w = find_game(DefaultRootWindow(display), 5);
    }
    if (!w)
        return 2;
    XSetInputFocus(display, w, RevertToParent, CurrentTime);
    XSync(display, False);
    puts(title);
    for (int i = 1; i < argc; ++i) {
        const char *arg = argv[i];
        if (arg[0] == '@') {
            if (!capture(w, arg+1))
                return 3;
        } else if ('0' <= arg[0] && arg[0] <= '9') {
            usleep(atoi(arg)*1000);
        } else {
            // Optional key holds for the built-in replay speed controls.
            int down = *arg != '-', up = *arg != '+';
            if (!down || !up)
                ++arg;
            KeyCode key = XKeysymToKeycode(display, XStringToKeysym(arg));
            if (!key)
                return 4;
            if (down) {
                XTestFakeKeyEvent(display, key, True, CurrentTime);
                XSync(display, False);
            }
            if (down && up) usleep(85000);
            if (up) {
                XTestFakeKeyEvent(display, key, False, CurrentTime);
                XSync(display, False);
            }
            if (down && up) usleep(100000);
        }
    }
    XCloseDisplay(display);
    return 0;
}
