#include "load.h"
#include <stdio.h>
#include <dlfcn.h>

EXPORT void LoadRun(const char * const libname,
             const char * const funcname,
             void *data)
{
	void (*fun)(void *);
	void *lib;
	lib = dlopen(libname, RTLD_LAZY);
	if (!lib) {
		printf("cannot open library '%s' (error %s)\n", libname, dlerror());
		return;
	}
	fun = (void (*)(void *))dlsym(lib, funcname);
	if (!fun) {
		printf("cannot load function '%s' from '%s' (error %s)\n", funcname, libname, dlerror());
		dlclose(lib);
		return;
	}
	fun(data);
	dlclose(lib);
}