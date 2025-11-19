#pragma once

#ifndef QLINKSHARED_H
#define QLINKSHARED_H


#ifdef QLINKXTOOLBOX_SHARED_LIB
#define QLINKXTOOLBOX_SHARED_EXPORT __declspec(dllexport)
#else
#define QLINKXTOOLBOX_SHARED_EXPORT __declspec(dllimport)
#endif

#endif // QLINKSHARED_H
