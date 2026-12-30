/* libtinfo.so.5 shim for FreeBASIC 1.10.1's fbc: forwards the five calls it
   uses to the system's libtinfo.so.6. Only the symbol versions differ. */
#include <dlfcn.h>
static void *h (void) {
	static void *lib;
	if (!lib) lib = dlopen ("libtinfo.so.6", RTLD_NOW | RTLD_GLOBAL);
	return lib;
}
#define FWD(ret, name, proto, args) \
	ret name proto { static ret (*f) proto; if (!f) f = (ret (*) proto) dlsym (h (), #name); return f args; }
FWD (int, tgetent, (char *bp, const char *name), (bp, name))
FWD (int, tgetflag, (const char *id), (id))
FWD (char *, tgetstr, (const char *id, char **area), (id, area))
FWD (char *, tgoto, (const char *cap, int col, int row), (cap, col, row))
FWD (int, tputs, (const char *str, int affcnt, int (*putc) (int)), (str, affcnt, putc))
/* Variables fbc's binary copies (it never really uses them) */
char *UP = 0, *BC = 0;
char PC = 0;
short ospeed = 0;
