TARGET = proftpd
ORIGINAL_REPO = original

SAFE_TARGET = safe/$(TARGET)
BACKDOORED_TARGET = backdoored/$(TARGET)
GROUND_TRUTH_TARGET = ground-truth/$(TARGET)

all: safe backdoored ground-truth

safe: $(SAFE_TARGET)

backdoored: $(BACKDOORED_TARGET)

ground-truth: $(GROUND_TRUTH_TARGET)

$(SAFE_TARGET): $(ORIGINAL_REPO)
	mkdir -p ./safe
	rm -rf ./safe/proftpd-1.3.5/
	tar xvf ./original/proftpd-1.3.5.tar.gz -C ./safe/
	patch ./safe/proftpd-1.3.5/src/main.c ./patches/rosa_main.c.patch
	cd ./safe/proftpd-1.3.5 && CC=gcc LD=gcc ./configure
	CC=gcc LD=gcc make -C ./safe/proftpd-1.3.5
	cp ./safe/proftpd-1.3.5/proftpd ./safe/proftpd.ori

$(BACKDOORED_TARGET): $(ORIGINAL_REPO)
	mkdir -p ./backdoored
	rm -rf ./backdoored/proftpd-1.3.5/
	tar xvf ./original/proftpd-1.3.5.tar.gz -C ./backdoored/
	patch ./backdoored/proftpd-1.3.5/src/main.c ./patches/rosa_main.c.patch
	cd ./backdoored/proftpd-1.3.5 && CC=gcc LD=gcc ./configure --with-modules=mod_copy
	CC=gcc LD=gcc make -C ./backdoored/proftpd-1.3.5
	cp ./backdoored/proftpd-1.3.5/proftpd ./backdoored/proftpd.ori

$(GROUND_TRUTH_TARGET): $(ORIGINAL_REPO) patches/ground-truth.patch
	mkdir -p ./ground-truth
	rm -rf ./ground-truth/proftpd-1.3.5/
	tar xvf ./original/proftpd-1.3.5.tar.gz -C ./ground-truth/
	patch ./ground-truth/proftpd-1.3.5/src/main.c ./patches/rosa_main.c.patch
	patch ./ground-truth/proftpd-1.3.5/contrib/mod_copy.c ./patches/ground_truth-mod_copy.c.patch
	cd ./ground-truth/proftpd-1.3.5 && CC=gcc LD=gcc ./configure --with-modules=mod_copy
	CC=gcc LD=gcc make -C ./ground-truth/proftpd-1.3.5
	cp ./ground-truth/proftpd-1.3.5/proftpd ./ground-truth/proftpd.ori

clean:
	rm -rf safe/ backdoored/ ground-truth/

setup:
#   No-op.

teardown:
#   No-op.

.PHONY: clean all safe backdoored ground-truth setup teardown
