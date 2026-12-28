#include "circus_reference.h"
#include <cassert>
#include <cmath>
int main(){using course_ref::PointLD;long double e=course_ref::regular_polygon_area_through_three({PointLD{0,0},PointLD{1,0},PointLD{0.5L,sqrtl(3.0L)/2}});assert(fabsl(e-sqrtl(3.0L)/4)<1e-9L);long double s=course_ref::regular_polygon_area_through_three({PointLD{0,0},PointLD{1,0},PointLD{1,1}});assert(fabsl(s-1)<1e-9L);}
