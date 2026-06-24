#include <stdio.h>
#include <stdint.h>

int main() {
    static char g_write_buffer[4096];
    int32_t buffer_index = 0;
    
    for (uint32_t i_eep = 0; i_eep < 100; i_eep++) {
        int written = sprintf(&g_write_buffer[buffer_index],
            "%lu,%.2hu-%.2hu-%.2hu,%.2hu:%.2hu:%.2hu,%f,%f,%0.2f,%u,%0.1f,%0.1f,%0.1f,%u,%0.1f,%hu,%0.1f\r\n",
            (unsigned long)(i_eep+1),
            (unsigned short)9,(unsigned short)6,(unsigned short)26,
            (unsigned short)10,(unsigned short)30,(unsigned short)5,
            23.123456,
            72.654321,
            1.23,
            180,
            32.9,
            45.1,
            999.8,
            11,
            1.2,
            (unsigned short)50,
            12.5
            );
        if (i_eep == 46 || i_eep == 47 || i_eep == 48 || i_eep == 49) {
            printf("Row %u: len=%d, buffer_index before=%d\n", i_eep+1, written, buffer_index);
            printf("Data: %s", &g_write_buffer[buffer_index]);
        }
        buffer_index += written;
        if (buffer_index >= 3900) {
            printf("FLUSH at row %u, buffer_index=%d\n", i_eep+1, buffer_index);
            buffer_index = 0;
        }
    }
    return 0;
}
