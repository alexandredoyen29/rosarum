.PHONY: clean

harness.so: harness.c
	$(CC) $(CFLAGS) -D_GNU_SOURCE -shared -fPIC $< -o $@ $(LDFLAGS) -ldl

clean:
	rm -f *.so