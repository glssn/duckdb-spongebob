#include "duckdb_extension.h"
#include <string.h>

DUCKDB_EXTENSION_EXTERN

extern size_t zig_spongebob_case(const char *input_ptr, size_t input_len, char *output_ptr);

#define MAX_STRING_LEN 65536
static char output_buffer[MAX_STRING_LEN];

static void spongebob_case_function(duckdb_function_info info, duckdb_data_chunk input, duckdb_vector output) {
    idx_t input_size = duckdb_data_chunk_get_size(input);
    duckdb_vector input_vec = duckdb_data_chunk_get_vector(input, 0);
    uint64_t *input_validity = duckdb_vector_get_validity(input_vec);
    duckdb_string_t *strings = (duckdb_string_t *)duckdb_vector_get_data(input_vec);

    for (idx_t row = 0; row < input_size; row++) {
        if (input_validity && !duckdb_validity_row_is_valid(input_validity, row)) {
            duckdb_vector_ensure_validity_writable(output);
            uint64_t *output_validity = duckdb_vector_get_validity(output);
            duckdb_validity_set_row_invalid(output_validity, row);
            continue;
        }

        duckdb_string_t *str = &strings[row];
        const char *str_data = duckdb_string_t_data(str);
        uint32_t str_len = duckdb_string_t_length(*str);

        size_t result_len = zig_spongebob_case(str_data, str_len, output_buffer);
        duckdb_vector_assign_string_element_len(output, row, output_buffer, result_len);
    }
}

DUCKDB_EXTENSION_ENTRYPOINT(duckdb_connection conn, duckdb_extension_info info, struct duckdb_extension_access *access) {
    duckdb_scalar_function func = duckdb_create_scalar_function();
    duckdb_scalar_function_set_name(func, "spongebob_case");

    duckdb_logical_type varchar_type = duckdb_create_logical_type(DUCKDB_TYPE_VARCHAR);
    duckdb_scalar_function_add_parameter(func, varchar_type);
    duckdb_scalar_function_set_return_type(func, varchar_type);
    duckdb_destroy_logical_type(&varchar_type);

    duckdb_scalar_function_set_function(func, spongebob_case_function);

    if (duckdb_register_scalar_function(conn, func) == DuckDBError) {
        access->set_error(info, "Failed to register spongebob_case function");
        duckdb_destroy_scalar_function(&func);
        return false;
    }
    duckdb_destroy_scalar_function(&func);

    return true;
}
