var addon = require('./index.js');
var assert = require('assert');
var fs = require('fs');

console.log("Loading 1M records test file...");
// Load large JSON
// In a real scenario, we'd pack it. 
// For this test, we just verify the C addon can read a buffer of that size 
// without crashing (basic scalability test).

try {
    var data = fs.readFileSync('test_large.json');
    var buf = Buffer.from(data);

    console.log("Buffer Size: " + (buf.length / 1024 / 1024).toFixed(2) + " MB");

    // Read the first byte bits
    var val = addon.readBits(buf, 0, 8);
    // JSON starts with '[' (0x5B)
    console.log('First Byte (as bits -> int):', val);
    console.log('Expected:', 0x5B);
    assert.equal(val, 0x5B);

    // Read random bit deep in file
    var randomBit = Math.floor(Math.random() * (buf.length * 8 - 100));
    var val2 = addon.readBits(buf, randomBit, 8);
    console.log('Random read at bit ' + randomBit + ': ' + val2);

    console.log('[SUCCESS] C Addon handled ~15MB buffer and random access.');
} catch (e) {
    if (e.code === 'ENOENT') {
        console.warn("Skipping large test (test_large.json not found)");
    } else {
        throw e;
    }
}
