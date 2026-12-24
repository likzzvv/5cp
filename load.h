#ifndef LOAD_H
#define LOAD_H

/* макрос для экспорта функций в Windows */
#define EXPORT __declspec(dllexport)

EXPORT void LoadRun(const char * const libname,
                    const char * const funcname,
                    void *data);

