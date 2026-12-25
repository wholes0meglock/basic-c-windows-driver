export MSYS2_ARG_CONV_EXCL := *

WDK = C:/Program Files (x86)/Windows Kits/10
WDK_VERSION = 10.0.28000.0
KMDF_VERSION = 1.35

MSVC = C:/Program Files/Microsoft Visual Studio/18/Community/VC/Tools/MSVC/14.52.37025
CC = "$(MSVC)/bin/Hostx64/x64/cl.exe"
LD = "$(MSVC)/bin/Hostx64/x64/link.exe"

INCLUDES = \
	/I"$(WDK)/Include/$(WDK_VERSION)/km" \
	/I"$(WDK)/Include/$(WDK_VERSION)/shared" \
	/I"$(WDK)/Include/$(WDK_VERSION)/km/crt" \
	/I"$(WDK)/Include/wdf/kmdf/$(KMDF_VERSION)"

LIBS = \
	/LIBPATH:"$(WDK)/Lib/$(WDK_VERSION)/km/x64" \
	/LIBPATH:"$(WDK)/Lib/wdf/kmdf/x64/$(KMDF_VERSION)"

CFLAGS = /c /kernel /W4 /Zl /D_AMD64_ /DAMD64 /D_WIN64 /DNTDDI_VERSION=0x0A000000 $(INCLUDES)

LDFLAGS = /DRIVER /SUBSYSTEM:NATIVE /ENTRY:DriverEntry /MACHINE:X64 /NODEFAULTLIB $(LIBS)

.PHONY: all clean

all: driver.sys

driver.obj: driver.c
	$(CC) $(CFLAGS) driver.c /Fo:driver.obj

driver.sys: driver.obj
	$(LD) $(LDFLAGS) driver.obj ntoskrnl.lib hal.lib WdfDriverEntry.lib /OUT:driver.sys

clean:
	@cmd.exe /C "del /F /Q driver.obj driver.sys"
