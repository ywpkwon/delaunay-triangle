//
//  LinearAl.h
//  OpenGltemp
//
//  Created by Youngwook Paul Kwon on 2/29/12.
//  Copyright (c) 2012 __MyCompanyName__. All rights reserved.
//

#ifndef OpenGltemp_LinearAl_h
#define OpenGltemp_LinearAl_h

#include <math.h>

extern double mat[2][2];

void invert();
void invert() 
{	
	double det=mat[0][0]*mat[1][1] - mat[0][1]*mat[1][0];
	
	double m00 = mat[1][1]/det;
	double m01 = -mat[0][1]/det;
	double m10 = -mat[1][0]/det;
	double m11 = mat[0][0]/det;
	
	mat[0][0] = m00; mat[1][0] = m10; mat[0][1] = m01; mat[1][1] = m11;
}

#endif
