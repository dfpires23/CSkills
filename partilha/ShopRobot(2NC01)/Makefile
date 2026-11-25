ACS = ac01 ac02 ac03 ac04 ac05 ac06 ac07 ac08 ac09 ac10 ac11 ac12

.PHONY: all run clean build $(ACS) $(addprefix run-,$(ACS)) $(addprefix clean-,$(ACS))

all: $(ACS)

# make run         -> compiles and runs the tests of every AC (stops at the first failure, use make -k run to continue)
run: $(addprefix run-,$(ACS))

clean: $(addprefix clean-,$(ACS))

# make ac09       -> compiles AC09
$(ACS): ac%:
	@if [ -f AC$*/Makefile ]; then $(MAKE) -C AC$*; else echo "AC$*: --- No Make available ---"; fi

# make run-ac09   -> compiles and runs the tests of AC09
$(addprefix run-,$(ACS)): run-ac%:
	@if [ -f AC$*/Makefile ]; then $(MAKE) -C AC$* run; else echo "AC$*: --- No Make available ---"; fi

# make clean-ac09 -> cleans AC09
$(addprefix clean-,$(ACS)): clean-ac%:
	@if [ -f AC$*/Makefile ]; then $(MAKE) -C AC$* clean; else echo "AC$*: --- No Make available ---"; fi

build:
	chmod +x ./build.sh
	./build.sh
