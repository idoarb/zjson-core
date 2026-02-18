var addon = require('bindings')('zjson');

module.exports = {
    // Expose the raw bit-reading C speed
    // Usage: zjson.readBits(buffer, bit_offset, bits_to_read)
    readBits: addon.readBits,

    // Future: Full C Traversal
    // query: addon.query 
};
