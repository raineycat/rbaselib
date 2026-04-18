#pragma once

#ifdef _WIN64
#ifdef libbase_EXPORTS
#define _LIBBASE_EXPORT __declspec(dllexport)
#else
#define _LIBBASE_EXPORT __declspec(dllimport)
#endif
#endif

#ifndef _LIBBASE_EXPORT
#define _LIBBASE_EXPORT
#endif
