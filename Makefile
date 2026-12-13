run: # запуск консольной версии без сборки
	@cd study && g++ *.cpp -o ./main && ./main

configure:
	@mkdir -p build
	@cd build && cmake ..

build: configure
	@cd build && cmake --build . && ./StudyWork