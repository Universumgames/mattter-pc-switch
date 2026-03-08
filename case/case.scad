include <parameters.scad>
use <helper.scad>

$fn=32;
make();

module make() {
    case_with_usbc_and_headers();
}

module electronics_box(){
    cube([case_inner_width + case_inner_tolerance, case_inner_length + case_inner_tolerance, case_inner_height + case_inner_tolerance], center=true);
    if(roofless){
        translate([0, 0, case_inner_additional_height / 2]) {
            cube([case_inner_width + case_inner_tolerance, case_inner_length + case_inner_tolerance, case_inner_additional_height + case_inner_tolerance + case_inner_height], center=true);
        }
    }
}

module case_raw(){
    difference(){
        cube([case_inner_width + case_inner_tolerance + 2 * wall_thickness, case_inner_length + case_inner_tolerance + 2 * wall_thickness, case_inner_height + case_inner_tolerance + 2 * wall_thickness], center=true);
        electronics_box();
    }
}

module case_with_usbc(){
    difference(){
        case_raw();
        translate([case_inner_width/2 + wall_thickness, case_inner_length / 2 - 19, case_inner_height / 2 - 20]) {
            rotate([0,0,90]) {
                scale([1.2, 1.2, 1.2]) {
                    usbc();
                }
            }
        }
    }
}

module case_with_usbc_and_headers(){
    difference(){
        case_with_usbc();
        headers();
    }
}

module headers(){
    translate([0, -case_inner_length / 2, case_inner_height / 2 - headers_height / 2]) {
        cube([headers_width, 50, headers_height], center=true);
        if(roofless){
            translate([0, 0, case_inner_additional_height / 2]) {
                cube([headers_width, 50, case_inner_additional_height + headers_height], center=true);
            }
        }
    }
}