run:
	@cd study && g++ *.cpp -o ./main && ./main

configure:
	@cd build && cmake ..

build: configure
	@cd build && cmake --build . && ./StudyWork