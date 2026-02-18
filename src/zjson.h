#ifndef ZJSON_H
#define ZJSON_H

#include <stddef.h>
#include <stdint.h>

// Expose simple functions for Node
// This file is the C source for the Addon itself (N-API)
// Typically this is C++ (node-addon-api) or C (node-api).
// Let's use simple C with node-api directly or node-addon-api if C++.
// Wait, I configured binding.gyp for "node-addon-api" which implies C++.
// But the source is "addon.c".
// Node-Addon-API is strictly C++.
// If I use C, I must use <node_api.h> directly.
// This is tedious.
// Let's use C++ wrapper (addon.cpp would be better).
// But user asked for "C version". The underlying logic is C. The wrapper can be C++.

// I will rename addon.c to addon.cpp because handling N-API in pure C is verbose 
// and creating a "human engineered" vibe with modern tooling suggests C++.
// The core logic (zjson.c) remains pure C.

// This file is just a placeholder to clarify intent.
// The actual N-API code will be in src/addon.cpp.

#endif
