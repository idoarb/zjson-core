/*
* ZJSON: High-Performance Binary JSON with Tiny Pointers
* C Addon Logic (N-API Optimized)
* This file implements the Node.js bindings for ZJSON.
*/
#include <node_api.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Bit Reader Logic ---
// Duplicated from zjson.c for simplicity in single-file compilation context
uint64_t bb_read(const uint8_t *data, size_t len, size_t bit_pos, int bits) {
    uint64_t val = 0;
    // Simple reader with bounds check
    for (int i = 0; i < bits; i++) {
        size_t byte_idx = bit_pos / 8;
        size_t bit_idx = bit_pos % 8;
        if (byte_idx >= len) return 0; // EOF protection
        int bit = (data[byte_idx] >> bit_idx) & 1;
        val |= ((uint64_t)bit << i);
        bit_pos++;
    }
    return val;
}

// N-API Wrapper Function: "readBits(buffer, offset_bits, bits_to_read)"
napi_value Method_ReadBits(napi_env env, napi_callback_info info) {
    size_t argc = 3;
    napi_value args[3];
    napi_get_cb_info(env, info, &argc, args, NULL, NULL);
    
    // Arg 0: Buffer check?
    bool is_buffer;
    napi_is_buffer(env, args[0], &is_buffer);
    if (!is_buffer) {
        napi_throw_type_error(env, NULL, "Argument 0 must be a Buffer");
        return NULL;
    }
    
    void* buffer_data;
    size_t buffer_length;
    napi_get_buffer_info(env, args[0], &buffer_data, &buffer_length);
    
    // Arg 1: Bit Offset
    int64_t bit_offset;
    napi_get_value_int64(env, args[1], &bit_offset);
    
    // Arg 2: Bits to Read
    int32_t bits_count;
    napi_get_value_int32(env, args[2], &bits_count);
    
    // Call C Logic
    // We pass bit_offset by value here as bb_read returns value, doesn't update pointer in this version
    // Wait, previous version updated pointer? No, this bb_read takes bit_pos by value and iterates local copy?
    // Let's check bb_read: `size_t bit_pos` (value). Yes.
    // In zjson.c benchmark usage, pointer was passed.
    // Let's stick to simple access for now.
    
    uint64_t val = bb_read((const uint8_t*)buffer_data, buffer_length, (size_t)bit_offset, bits_count);
    
    // Return Number
    napi_value result;
    napi_create_double(env, (double)val, &result); 
    
    return result;
}

// Init Module
napi_value Init(napi_env env, napi_value exports) {
    napi_value fn;
    napi_create_function(env, "readBits", NAPI_AUTO_LENGTH, Method_ReadBits, NULL, &fn);
    napi_set_named_property(env, exports, "readBits", fn);
    return exports;
}

NAPI_MODULE(NODE_GYP_MODULE_NAME, Init)
