all:
	@mkdir -p build/
	@c++ test/main.cpp core/processor.cpp -o build/test.run