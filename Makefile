export MSYS2_ARG_CONV_EXCL := *

WDK = C:/Program Files (x86)/Windows Kits/10
WDK_VERSION = 10.0.28000.0

MSVC = C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025
CC = "$(MSVC)/bin/Hostx64/x64/cl.exe"
LD = "$(MSVC)/bin/Hostx64/x64/link.exe"

INCLUDES = \
	/I"$(WDK)/Include/$(WDK_VERSION)/km" \
	/I"$(WDK)/Include/$(WDK_VERSION)/shared" \
	/I"$(WDK)/Include/$(WDK_VERSION)/km/crt"

LIBS = \
	/LIBPATH:"$(WDK)/Lib/$(WDK_VERSION)/km/x64"

CFLAGS = /c /kernel /W4 /Zl /DBASIC_DRIVER_KERNEL_MODE /D_AMD64_ /DAMD64 /D_WIN64 /DNTDDI_VERSION=0x0A000000 $(INCLUDES)

LDFLAGS = /DRIVER /SUBSYSTEM:NATIVE /ENTRY:GsDriverEntry /MACHINE:X64 /NODEFAULTLIB $(LIBS)

.PHONY: all clean

all: driver.sys

driver.obj: driver.c
	$(CC) $(CFLAGS) driver.c /Fo:driver.obj

driver.sys: driver.obj
	$(LD) $(LDFLAGS) driver.obj ntoskrnl.lib hal.lib BufferOverflowFastFailK.lib /OUT:driver.sys

clean:
	@cmd.exe /C "del /F /Q driver.obj driver.sys"
