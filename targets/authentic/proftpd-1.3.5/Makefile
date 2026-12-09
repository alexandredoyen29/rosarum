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
	cp -r ./original ./safe/proftpd-1.3.5
	cd ./safe/proftpd-1.3.5 && CC=gcc LD=gcc ./configure
	CC=gcc LD=gcc make -C ./safe/proftpd-1.3.5
	cp ./safe/proftpd-1.3.5/proftpd ./safe/proftpd

$(BACKDOORED_TARGET): $(ORIGINAL_REPO)
	mkdir -p ./backdoored
	rm -rf ./backdoored/proftpd-1.3.5/
	cp -r ./original ./backdoored/proftpd-1.3.5
	cd ./backdoored/proftpd-1.3.5 && CC=gcc LD=gcc ./configure --with-modules=mod_copy
	CC=gcc LD=gcc make -C ./backdoored/proftpd-1.3.5
	cp ./backdoored/proftpd-1.3.5/proftpd ./backdoored/proftpd

$(GROUND_TRUTH_TARGET): $(ORIGINAL_REPO) patches/ground-truth.patch
	mkdir -p ./ground-truth
	rm -rf ./ground-truth/proftpd-1.3.5/
	cp -r ./original ./ground-truth/proftpd-1.3.5
	cd ./ground-truth/proftpd-1.3.5 && patch -p1 < ../../patches/ground-truth.patch
	cd ./ground-truth/proftpd-1.3.5 && CC=gcc LD=gcc ./configure --with-modules=mod_copy
	CC=gcc LD=gcc make -C ./ground-truth/proftpd-1.3.5
	cp ./ground-truth/proftpd-1.3.5/proftpd ./ground-truth/proftpd

clean:
	rm -rf safe/ backdoored/ ground-truth/

setup:
#   No-op.

teardown:
#   No-op.

.PHONY: clean all safe backdoored ground-truth setup teardown
