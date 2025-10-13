target:
	
	-rm -rf tracer_build
	-rm -rf tracee_build
	
	mkdir tracer_build
	cd tracer_build; \
	cmake ../tracer; \
	make
	
	mkdir tracee_build
	cd tracee_build; \
	cmake ../tracee; \
	make
	
	./tracer_build/tracer --exec ./tracee_build/tracee --var a
	
	./tracer_build/Google_tests/Google_Tests_run
