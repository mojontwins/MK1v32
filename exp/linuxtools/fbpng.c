/* fbpng replacement for the MK1 tools on Linux, on top of libpng.
   png_load returns a FreeBASIC "new style" 32 bpp image (as ImageCreate
   would), so ImageDestroy can free it. Strings come as FBSTRING *. */
#include <png.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char *data; long len; long size; } FBSTRING;
typedef struct { unsigned int type; int bpp; unsigned int width, height, pitch; unsigned char reserved [12]; } FBIMG;

static const char *cstr (FBSTRING *s) { return (s && s->data) ? s->data : ""; }

void *png_load (FBSTRING *filename, int target) {
	png_image im;
	memset (&im, 0, sizeof im);
	im.version = PNG_IMAGE_VERSION;
	if (!png_image_begin_read_from_file (&im, cstr (filename))) return NULL;
	im.format = PNG_FORMAT_BGRA;
	unsigned pitch = (im.width * 4 + 15) & ~15u;
	/* As FB's own allocator: 16-byte aligned, with the malloc pointer just
	   before the image (ImageDestroy frees that one). */
	void *raw = malloc (sizeof (FBIMG) + (size_t) pitch * im.height + 15 + sizeof (void *));
	if (!raw) { png_image_free (&im); return NULL; }
	FBIMG *img = (FBIMG *) (((size_t) raw + sizeof (void *) + 15) & ~(size_t) 15);
	((void **) img) [-1] = raw;
	memset (img, 0, sizeof (FBIMG));
	img->type = 7; img->bpp = 4; img->width = im.width; img->height = im.height; img->pitch = pitch;
	if (!png_image_finish_read (&im, NULL, (unsigned char *) (img + 1), pitch, NULL)) { free (raw); return NULL; }
	/* Opaque, as FB's RGB () */
	for (unsigned y = 0; y < im.height; y ++) {
		unsigned char *p = (unsigned char *) (img + 1) + (size_t) y * pitch;
		for (unsigned x = 0; x < im.width; x ++) p [x * 4 + 3] = 255;
	}
	return img;
}

void *png_load_mem (void *buffer, long len, int target) { return NULL; }

int png_save (FBSTRING *filename, void *img) {
	FBIMG *i = img;
	png_image im;
	memset (&im, 0, sizeof im);
	im.version = PNG_IMAGE_VERSION;
	im.width = i->width; im.height = i->height; im.format = PNG_FORMAT_BGRA;
	return png_image_write_to_file (&im, cstr (filename), 0, i + 1, i->pitch, NULL) ? 0 : 1;
}

void png_destroy (void *buffer) { if (buffer) free (((void **) buffer) [-1]); }

void png_dimensions (FBSTRING *filename, unsigned long *w, unsigned long *h) {
	png_image im;
	memset (&im, 0, sizeof im);
	im.version = PNG_IMAGE_VERSION;
	*w = *h = 0;
	if (png_image_begin_read_from_file (&im, cstr (filename))) { *w = im.width; *h = im.height; png_image_free (&im); }
}

void png_dimensions_mem (void *buffer, unsigned long *w, unsigned long *h) { *w = *h = 0; }
