#ifndef LIB_H
#define LIB_H

#include "api.h"
#include "prot.h"
#include "types.h"

#ifndef va_list
typedef __builtin_va_list va_list;
# define va_start(v,l)  __builtin_va_start(v,l)
# define va_end(v)      __builtin_va_end(v)
# define va_arg(v,l)    __builtin_va_arg(v,l)
# define va_copy(d,s)   __builtin_va_copy(d,s)
typedef struct __va_list_tag __va_list_tag;
#endif // !va_list

typedef struct Efi_lib_flags_t {
	char lib_initialized: 1;
} Efi_lib_flags_t;

typedef struct {
	void    *framebuffer_pointer;
	uint32  horizontal_resolution;
	uint32  vertical_resolution;
	uint32  pixels_per_scanline;
} Kernel_Boot_Video_Mode_Info;


typedef struct {
	efi_system_table_t      *sys;
	efi_boot_services_t     *boot;
	efi_runtime_services_t  *runtime;
} global_t;


extern Efi_lib_flags_t efi_flags;
extern global_t global;

extern efi_guid_t efi_global_variable;


// NOTE: put it in efi-debug.h
extern uint64     efi_debug;
extern void initialize_lib(efi_handle_t ImageHandle, efi_system_table_t *SystemTable);
extern void efi_debug_variable();

extern uint64 printf(const char *fmt, ...);

extern uint64 errorf(const char *fmt, ...);
extern uint64 werrorf(unsigned short *fmt, ...);

extern uint64 vprint(unsigned char*, va_list args, simple_text_output_interface_t *out);
extern uint64 vwprint(unsigned short*, va_list args, simple_text_output_interface_t *out);
extern uint64 wprintf(unsigned short *fmt, ...);

// Exit the system
extern void exit(efi_status exit_status, int64 data_size, int16 *data);
extern void efi_error(efi_status status, char *fmt, ...);
extern void wefi_error(efi_status status, wuchar *fmt, ...);
void *memcpy(void *dest, const void *src, uint64 n);
int memcmp(const void *dest, const void *src, uint64 n);

#define ON_ERR(status, body, ...)       \
	if (status < 0) {                   \
		efi_error(status, __VA_ARGS__); \
		body;                           \
	}


void init_graphics(efi_handle_t img_handle, void *linux_kernel_screen_info);

void setup_kernel_paging();
efi_status load_root_fs(efi_file_t **root_fs);
efi_status init_mmap(struct boot_params *boot_params, uint64 *memory_map_key);
extern void shutdown();

#endif // !LIB_H
