/* late.h
 * Libraries opened when they are first wanted
 * This file is a part of the Links program, released under GPL.
 */

#include <dlfcn.h>

/* Says in the program, in a section .note.dlopen, what the library is for:
   https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define LATE_NOTE(feature, description, soname) \
	LATE_NOTE_(feature, "[{\"feature\":\"" #feature "\",\"description\":\"" description "\",\"priority\":\"recommended\",\"soname\":[\"" soname "\"]}]")
#define LATE_NOTE_(feature, json_) \
	static const struct { \
		unsigned int namesz, descsz, type; \
		char vendor[4]; \
		char json[sizeof(json_)]; \
	} late_note_##feature __attribute__((used, aligned(4), section(".note.dlopen"))) = { \
		4, sizeof(json_), 0x407c0c0a, "FDO", json_ \
	};

/* F is a macro that gives each of the library's functions to its argument */
#define LATE_DECLARE(f) static __typeof__(f) *late_##f;
#define LATE_GET(f) && (*(void **)&late_##f = dlsym(lib, #f))

/* int late_FEATURE(void): whether the library is there.  If not, dlerror()
   says why. */
#define LATE_LIBRARY(feature, description, soname, F) \
	LATE_NOTE(feature, description, soname) \
	F(LATE_DECLARE) \
	int late_##feature(void) \
	{ \
		static int there = 0; \
		void *lib; \
		if (!there) there = (lib = dlopen(soname, RTLD_NOW)) F(LATE_GET); \
		return there; \
	}
