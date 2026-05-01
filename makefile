FRAG=-lm -shared -fpic -ggdb -g3
DEST=bin

cglsl:
	gcc cglsl.c -o $(DEST)/cglsl -lSDL3 -lm -ggdb -g3
	make shaders

shaders:
	gcc frag_hsb.c -o $(DEST)/frag_hsb.temp.so $(FRAG)
	gcc frag_dist_field.c -o $(DEST)/frag_dist_field.temp.so $(FRAG)
	gcc frag_dist_field2.c -o $(DEST)/frag_dist_field2.temp.so $(FRAG)
	mv $(DEST)/frag_hsb.temp.so $(DEST)/frag_hsb.so
	mv $(DEST)/frag_dist_field.temp.so $(DEST)/frag_dist_field.so
	mv $(DEST)/frag_dist_field2.temp.so $(DEST)/frag_dist_field2.so

.PHONY: cglsl shaders
