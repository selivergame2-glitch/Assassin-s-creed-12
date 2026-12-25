# Wrapper around SGDK's generic project makefile.
ifndef GDK
$(error Set GDK to your SGDK installation directory)
endif

.PHONY: all clean
all:
	$(GDK)/bin/make -f $(GDK)/makefile.gen

clean:
	$(GDK)/bin/make -f $(GDK)/makefile.gen clean
