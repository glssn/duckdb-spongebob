const std = @import("std");

pub export fn zig_spongebob_case(
    input_ptr: [*]const u8,
    input_len: usize,
    output_ptr: [*]u8,
) callconv(.c) usize {
    const input = input_ptr[0..input_len];
    const output = output_ptr[0..input_len];

    var prng = std.Random.DefaultPrng.init(@intCast(std.time.timestamp()));
    var random = prng.random();

    for (input, 0..) |char, i| {
        if (isLetter(char)) {
            if (random.boolean()) {
                output[i] = toUpper(char);
            } else {
                output[i] = toLower(char);
            }
        } else {
            output[i] = char;
        }
    }

    return input_len;
}

fn isLetter(c: u8) bool {
    return (c >= 'a' and c <= 'z') or (c >= 'A' and c <= 'Z');
}

fn toLower(c: u8) u8 {
    if (c >= 'A' and c <= 'Z') {
        return c + 32;
    }
    return c;
}

fn toUpper(c: u8) u8 {
    if (c >= 'a' and c <= 'z') {
        return c - 32;
    }
    return c;
}
