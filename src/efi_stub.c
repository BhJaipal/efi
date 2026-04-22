#define EFI_PARAMS_1  size_t arg1
#define EFI_PARAMS_2  EFI_PARAMS_1, size_t arg2
#define EFI_PARAMS_3  EFI_PARAMS_2, size_t arg3
#define EFI_PARAMS_4  EFI_PARAMS_3, size_t arg4
#define EFI_PARAMS_5  EFI_PARAMS_4, size_t arg5
#define EFI_PARAMS_6  EFI_PARAMS_5, size_t arg6
#define EFI_PARAMS_7  EFI_PARAMS_6, size_t arg7
#define EFI_PARAMS_8  EFI_PARAMS_7, size_t arg8
#define EFI_PARAMS_9  EFI_PARAMS_8, size_t arg9
#define EFI_PARAMS_10 EFI_PARAMS_9, size_t arg10
/* Expand as needed up to n */

/* Helper to define the call list: arg1, arg2... */
#define EFI_ARGS_1    arg1
#define EFI_ARGS_2    EFI_ARGS_1, arg2
#define EFI_ARGS_3    EFI_ARGS_2, arg3
#define EFI_ARGS_4    EFI_ARGS_3, arg4
#define EFI_ARGS_5    EFI_ARGS_4, arg5
#define EFI_ARGS_6    EFI_ARGS_5, arg6
#define EFI_ARGS_7    EFI_ARGS_6, arg7
#define EFI_ARGS_8    EFI_ARGS_7, arg8
#define EFI_ARGS_9    EFI_ARGS_8, arg9
#define EFI_ARGS_10   EFI_ARGS_9, arg10

/**
 * The efi_call macro
 * Generates a wrapper function for 'n' arguments of type size_t.
 */
#define efi_call(n) \
	size_t efi_call##n(size_t (*fn)(EFI_PARAMS_##n), EFI_PARAMS_##n) { \
		return (size_t)fn(EFI_ARGS_##n); \
	}

typedef unsigned long long size_t;
unsigned long long efi_call0(unsigned long long (*fn)()) { return fn(); }

efi_call(1)
efi_call(2)
efi_call(3)
efi_call(4)
efi_call(5)
efi_call(6)
efi_call(7)
efi_call(8)
efi_call(9)
efi_call(10)
