// portrait fit coupon, face down bezel at right. mm
$fn=40;
difference(){
 cube([128,204,20]);
 translate([2,2,2])cube([124,200,20]);
 translate([57,-1,5])cube([14,4,7]);
}
translate([136,0,0])difference(){
 union(){cube([128,204,2]);translate([2.4,2.4,2])difference(){
 cube([123.2,199.2,2]);translate([2,2,-1])cube([119.2,195.2,4]);}}
 translate([14,28,-1])cube([100,166,6]);
 for(x=[22,64,106])translate([x,14,-1])cylinder(d=9,h=6);
}
