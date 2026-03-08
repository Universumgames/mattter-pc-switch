include <parameters.scad>;

// Generate a cube with rounded edges
module rounded_cube(size, radius, center=false) {
  offset = center ? [0, 0, 0] : [radius, radius, radius];
	translate(offset) minkowski() {
		cube(size = [
			size[0] - (radius * 2),
			size[1] - (radius * 2),
			size[2] - (radius * 2)
		], center=center);
		sphere(r = radius);
	}
}

module usbc() {
    rounded_cube([usbc_width + usbc_tolerance, 40, usbc_height + usbc_tolerance], 1.4, center = true);
}

