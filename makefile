CC = g++
SRC = tiny_ray_caster.cpp
OUT = image_output
hellomake: $(SRC)
	@$(CC) $(SRC) -o $(OUT); \
	echo "Output file [$(OUT)] generated. Run file (this will display the first frame)? [y/n]"; \
	read runfile; \
	if [ "$$runfile" = "y" ]; then \
		./$(OUT); \
		magick imgs/frames/00000.ppm out.jpg; \
		catimg out.jpg; \
	fi;


display:
	@cd imgs/frames; \
	if [ ! -d "output_frames" ]; then \
		mkdir output_frames; \
	fi; \
	for frame in *; \
		do magick "$$frame" output_frames/"$$frame".jpg; \
		done; \
	printf "\033[?1049h\e[?25l"; \
	i=0; \
	while [ $$i -le 360 ]; do \
	for frame in output_frames/*; \
		do printf "\033[H%b\n";\
		catimg -H 110 $$frame; \
		((i++)); \
		sleep 0.015; \
	done; \
	done; \
	clear; \
        cd ../../;	

record:
	@cd imgs/frames/output_frames;
	ffmpeg -r 10 -vcodec libx264 -crf 18 -pix_fmt yuv420p \
       -i 0%04d.png ../../../recording.mp4

clean: 
	@cd images/frames; \
	rm -rf out.jpg; \
	find . -name "*.ppm" -type f -delete; \
	cd ../../; \
	echo "$(OUT) and image files deleted.";

