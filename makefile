CC = g++
SRC = tiny_ray_caster.cpp
OUT = image_output
OUTIMG = out
hellomake: $(SRC)
	@$(CC) $(SRC) -g -o $(OUT); \
	./$(OUT); \
	echo "Output file [$(OUT)] generated and executed";


animation:
	@cd imgs/frames; \
	if [ ! -d "output_frames" ]; then \
		mkdir output_frames; \
	fi; \
	for frame in *; \
		do magick "$$frame" output_frames/"$$frame".jpg; \
		done; \
	printf "\033[?1049h\e[?25l"; \
	i=0; \
	while [ $$i -le 180 ]; do \
	for frame in output_frames/*; \
		do printf "\033[H%b\n";\
		catimg -H 110 $$frame; \
		((i++)); \
		sleep 0.015; \
	done; \
	done; \
	clear; \
        cd ../../;	

display:
	@cd imgs; \
	magick "out.ppm" "out.jpg"; \
       	catimg -H 110 "out.jpg"; \
	cd ../;	

clean: 
	@cd images/frames; \
	rm -rf out.jpg; \
	find . -name "*.ppm" -type f -delete; \
	cd output_frames; \
	find . -name "*.jpg" -type f -delete; \
	cd ../../../; \
	echo "$(OUT) and image files deleted.";

run:
	@@make clean ; \
	make; \
	make display;
	
