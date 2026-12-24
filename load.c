#include "load.h"
#include <stdio.h>
#ifdef _WIN32
  #include <windows.h>
#else
  #include <dlfcn.h>
#endif

EXPORT void LoadRun(const char * const libname,
             const char * const funcname,
             void *data)
{
    void (*fun)(void *);
#ifdef _WIN32
	HMODULE lib; //дескриптор 
    lib = LoadLibraryA(libname); //ищет библиотеку, загружает в оп и возвращает дескриптор
    if (!lib) {
        printf("cannot open library '%s' (error %lu)\n",
               libname, GetLastError()); // возвращаем код последней ошибки
        return;
    }

    fun = (void (*)(void *))GetProcAddress(lib, funcname); //из найденной библиотеки возвращает адрес функции в памяти 
    if (!fun) {
        printf("cannot load function '%s' from '%s'\n",
               funcname, libname);
        FreeLibrary(lib); // выгрузка библиотеки
        return;
    }

    fun(data);          // вызов функции из DLL 

    FreeLibrary(lib);   // выгрузка библиотеки 
#else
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
#endif
}