target:
	
	mkdir tracer_build
	cd tracer_build; \
	cmake ../tracer; \
	make
	
	mkdir tracee_build
	cd tracee_build; \
	cmake ../tracee; \
	make
	
	./tracer_build/tracer --exec ./tracee_build/tracee --var a
	
