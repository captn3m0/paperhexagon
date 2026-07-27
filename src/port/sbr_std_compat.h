// Compile prelude for vendor/addons/ofxShapeBatchRenderer (Zach Gage, v1.0,
// 2011) — injected with -include on that one translation unit by gen_ninja.sh.
//
// The addon is compiled straight from its pinned upstream commit, unmodified.
// Its only incompatibility with a modern openFrameworks is age: it reports
// over-allocation with bare `cerr << ... << endl`, which worked in OF 0.7
// because ofMain.h did `using namespace std;`. OF dropped that in 0.10, so the
// unqualified names no longer resolve.
//
// Injecting the two `using` declarations ahead of the TU is enough to build it
// as-is, and keeps the submodule a pristine upstream checkout — no patch, no
// fork. Nothing else in the build sees this header.
#pragma once
#include <iostream>
using std::cerr;
using std::endl;
