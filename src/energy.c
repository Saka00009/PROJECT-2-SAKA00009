#include "energy.h"

#include <stdlib.h>
#include <string.h>

#include "indexing.h"
#include "util.h"

uint32_t max(uint32_t a, uint32_t b) { return a > b ? a : b; }

uint32_t min(uint32_t a, uint32_t b) { return a < b ? a : b; }

/**
 * Calculate the difference of two color values @p a and @p b.
 * The result is the sum of the squares of the differences of the three (red,
 * green and blue) color components.
 * */
inline uint32_t diff_color(struct pixel const a, struct pixel const b) {
    // TODO implement (assignment 3.2)
    int x = ((a.r) - (b.r)) * ((a.r) - (b.r));
    int y = ((a.g) - (b.g)) * ((a.g) - (b.g));
    int z = ((a.b) - (b.b)) * ((a.b) - (b.b));
    int difcolor = x + y + z;
    return (uint32_t)difcolor;
}

/**
 * Calculate the total energy at every pixel of the image @p `img`,
 * but only considering columns with index less than @p `w`.
 * To this end, first calculate the local energy and use it to calculate the
 * total energy.
 * @p `energy` is expected to have allocated enough space
 * to represent the energy for every pixel of the whole image @p `img.
 * @p `w` is the width up to (excluding) which column in the image the energy
 * should be calculated. The energy is expected to be stored exactly analogous
 * to the image, i.e. you should be able to access the energy of a pixel with
 * the same array index.
 */
void calculate_energy(uint32_t* const energy, struct image* const img,
                      int const w) {
    // TODO implement (assignment 3.2)
    uint32_t locen = 0;
    for (int x = 0; x < w; x++) {
        for (int y = 0; y < img->h; y++) {
            if (x == 0 && y == 0) {
                locen = 0;
            } else if (y == 0) {
                locen = diff_color(img->pixels[yx_index(y, x, w)],
                                   img->pixels[yx_index(y, x - 1, w)]);
            } else if (x == 0) {
                locen = diff_color(img->pixels[yx_index(y, x, w)],
                                   img->pixels[yx_index(y - 1, x, w)]);
            } else {
                locen = diff_color(img->pixels[yx_index(y, x, w)],
                                   img->pixels[yx_index(y - 1, x, w)]) +
                        diff_color(img->pixels[yx_index(y, x, w)],
                                   img->pixels[yx_index(y, x - 1, w)]);
            }
            energy[yx_index(y, x, w)] = locen;
        }
    }
    for (int x = 0; x < w; x++) {
        for (int y = 0; y < img->h; y++) {
            uint32_t locen = energy[yx_index(y, x, w)];
            uint32_t minindex;
            if (y == 0) {
                minindex = 0;
            } else if (x == 0) {
                minindex = min(energy[yx_index(y - 1, x, w)],
                               energy[yx_index(y - 1, x + 1, w)]);
            } else if (x == w - 1) {
                minindex = min(energy[yx_index(y - 1, x - 1, w)],
                               energy[yx_index(y - 1, x, w)]);
            } else {
                minindex = min(min(energy[yx_index(y - 1, x, w)],
                                   energy[yx_index(y - 1, x + 1, w)]),
                               energy[yx_index(y - 1, x - 1, w)]);
            }

            energy[yx_index(y, x, w)] = locen + minindex;
        }
    }
}

/**
 * Calculate the index of the column with the least energy in bottom row.
 * Expects that @p `energy` holds the energy of every pixel of @p `img` up to
 * column (excluding) @p `w`. Columns with index `>= w` are not considered as
 * part of the image.
 * @p `w0` states the width of the energy matrix @p `energy`
 * @p `h` states the height of the energy matrix @p `energy`
 */
int calculate_min_energy_column(uint32_t const* const energy, int const w0,
                                int const w, int const h) {
    // TODO implement (assignment 3.2)
    uint32_t initial = energy[yx_index(h - 1, 0, w0)];
    int index = 0;
    for (int x = 0; x < w; x++) {
        if (energy[yx_index(h - 1, x, w0)] < initial) {
            index = x;
            initial = energy[yx_index(h - 1, x, w0)];

        } else if (energy[yx_index(h - 1, x, w0)] == initial) {
            index;
            initial = energy[yx_index(h - 1, x, w0)];
        } else {
            index;
        }
    }
    return index;
}
/**
 * Calculate the optimal path (i.e. least energy), according to the energy
 * entries in @p `energy` up to (excluding) column @p `w`. The path is stored in
 * @p `seam`. Columns with index `>= w` are not considered as part of the image.
 * @p `x` is the index in the bottom row where the seam starts.
 * @p `w0` states the width of the energy matrix @p `energy`
 * @p `h` states the height of the energy matrix @p `energy`
 */
void calculate_optimal_path(uint32_t const* const energy, int const w0,
                            int const w, int const h, int x,
                            uint32_t* const seam) {
    // TODO implement (assignment 3.2)
    seam[h - 1] = x;

    for (int a = h - 2; a >= 0; a--) {
        int newindex = x;

        uint32_t p = energy[yx_index(a, x, w0)];
        uint32_t q = 0;
        uint32_t r = 0;

        if (x - 1 >= 0 && x + 1 <= w - 1) {
            q = energy[yx_index(a, x - 1, w0)];
            r = energy[yx_index(a, x + 1, w0)];
            if (q <= r && q < p) {
                newindex = x - 1;

            } else if (r < q && r < p) {
                newindex = x + 1;
            } else {
                newindex = x;
            }
        } else if (x - 1 < 0 && x + 1 <= w - 1) {
            r = energy[yx_index(a, x + 1, w0)];
            if (p <= r) {
                newindex = x;
            } else {
                newindex = x + 1;
            }
        }

        else if (x + 1 > w - 1 && x - 1 >= 0) {
            q = energy[yx_index(a, x - 1, w0)];
            if (p <= q) {
                newindex = x;
            } else {
                newindex = x - 1;
            }
        }

        seam[a] = newindex;
        x = newindex;
    }
}
