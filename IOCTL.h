#pragma once 

// If compiled in a kernel-mode environment, include ntddk.h.
// If compiled in a user-mode environment, include Windows.h and winioctl.h.

#ifdef BASIC_DRIVER_KERNEL_MODE
    #include <ntddk.h> 
#else
    #include <Windows.h>
    #include <winioctl.h>
#endif

#define IOCTL_CPU_GET_VENDOR CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_READ_ACCESS)
//vendor is a 12-character identifier returned using CPUID instruction(13 bytes with a \0 character at the end of the string)

#define IOCTL_CPU_GET_BRAND CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_READ_ACCESS)
//actual brand with the product line, also returned using CPUID instruction

#define IOCTL_CPU_GET_SIGNATURE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_READ_ACCESS)
//hexadecimal value consisting of encoded information about the processor, also returned using CPUID instruction... :D

#define IOCTL_CPU_GET_FEATURES CTL_CODE(FILE_DEVICE_UNKNOWN, 0x803, METHOD_BUFFERED, FILE_READ_ACCESS)
//to find out whether several features are available on the processor(example: VMX operation in the form of VT-x on Intel processors...)

//CTL_CODE returns a single 32-bit long bitmask

//different IOCTL codes defined for getting different information related to the CPU (0x800, 0x801, etc.. are the function fields) 

//0x800-0xFFF is the range reserved for custom/private driver functions (so use them!!)

//technically you could perform a huge variety of operations with a kernel-mode driver, but as a basic tutorial, its kept read-only, and for retrieving trivial information


typedef struct _CPU_FEATURES{
	BOOLEAN SSE3;
	BOOLEAN VMX;
	BOOLEAN AES_NI;
} CPU_FEATURES, *PCPU_FEATURES;

#define CPU_BRAND_SIZE 49
#define CPU_VENDOR_SIZE 13
#define CPU_SIGNATURE_SIZE 4
#define CPU_FEATURES_SIZE sizeof(CPU_FEATURES)
//3 different features which can or cannot be supported by the processor
