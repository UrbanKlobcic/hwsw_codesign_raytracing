#include "v3norm.h"

#include <stdio.h>
#include "fix16.h"
#include <stdbool.h>

//#pragma GCC optimize("unroll-loops")
//#pragma GCC optimize("O3")

#ifdef NIOS2_TARGET

void v3norm(fix16_t* values, uint32_t count)
{

    int loop_unroll = 4;

    for (uint32_t i=0; i<count;i+= loop_unroll) {
        if(i > count-loop_unroll){
            for (i = i-loop_unroll; i<count;i++) {
                fix16_t x = values[3*i];
                fix16_t y = values[3*i+1];
                fix16_t z = values[3*i+2];

                fix16_t sum1 = ALT_CI_CI_MUL(y,y) + ALT_CI_CI_MUL(z,z);
                fix16_t sum2 = ALT_CI_CI_MUL(x,x) + sum1;

                IOWR(AVALON_MM_SQRT_BASE, 0, sum2);
                while(IORD(AVALON_MM_SQRT_BASE, 0)); // Wait for sqrt result
                fix16_t len = IORD(AVALON_MM_SQRT_BASE, 1); 

                ALT_CI_CI_DIV(0, x, len);
                ALT_CI_CI_DIV(0, y, len);
                ALT_CI_CI_DIV(0, z, len);

                values[3*i] = ALT_CI_CI_DIV(1, 0, 0);
                values[3*i+1] = ALT_CI_CI_DIV(1, 0, 0);
                values[3*i+2] = ALT_CI_CI_DIV(1, 0, 0);
            }
        }else{                              
            fix16_t x0 = values[3*i];   
            fix16_t y0 = values[3*i+1]; 
            fix16_t z0 = values[3*i+2]; 

            fix16_t x1 = values[3*(i+1)]; 
            fix16_t y1 = values[3*(i+1)+1];
            fix16_t z1 = values[3*(i+1)+2];

            fix16_t x2 = values[3*(i+2)];
            fix16_t y2 = values[3*(i+2)+1];
            fix16_t z2 = values[3*(i+2)+2];

            fix16_t x3 = values[3*(i+3)];
            fix16_t y3 = values[3*(i+3)+1];
            fix16_t z3 = values[3*(i+3)+2];

            fix16_t x0_2 = ALT_CI_CI_MUL(x0,x0);
            fix16_t x1_2 = ALT_CI_CI_MUL(x1,x1);
            fix16_t x2_2 = ALT_CI_CI_MUL(x2,x2);
            fix16_t x3_2 = ALT_CI_CI_MUL(x3,x3);

            fix16_t y0_2 = ALT_CI_CI_MUL(y0,y0);
            fix16_t y1_2 = ALT_CI_CI_MUL(y1,y1);
            fix16_t y2_2 = ALT_CI_CI_MUL(y2,y2);
            fix16_t y3_2 = ALT_CI_CI_MUL(y3,y3);

            fix16_t z0_2 = ALT_CI_CI_MUL(z0,z0);
            fix16_t z1_2 = ALT_CI_CI_MUL(z1,z1);
            fix16_t z2_2 = ALT_CI_CI_MUL(z2,z2);
            fix16_t z3_2 = ALT_CI_CI_MUL(z3,z3);

            fix16_t sum0 = x0_2 + y0_2 + z0_2;
            fix16_t sum1 = x1_2 + y1_2 + z1_2;
            fix16_t sum2 = x2_2 + y2_2 + z2_2;
            fix16_t sum3 = x3_2 + y3_2 + z3_2;

            IOWR(AVALON_MM_SQRT_BASE, 0, sum0);
            IOWR(AVALON_MM_SQRT_BASE, 0, sum1);
            IOWR(AVALON_MM_SQRT_BASE, 0, sum2);
            IOWR(AVALON_MM_SQRT_BASE, 0, sum3);

            while(IORD(AVALON_MM_SQRT_BASE, 0));
            fix16_t len0 = IORD(AVALON_MM_SQRT_BASE, 1); 
            ALT_CI_CI_DIV(0, x0, len0);
            ALT_CI_CI_DIV(0, y0, len0);
            ALT_CI_CI_DIV(0, z0, len0);

            //while(IORD(AVALON_MM_SQRT_BASE, 0));
            fix16_t len1 = IORD(AVALON_MM_SQRT_BASE, 1); 
            ALT_CI_CI_DIV(0, x1, len1);
            ALT_CI_CI_DIV(0, y1, len1);
            ALT_CI_CI_DIV(0, z1, len1);

            //while(IORD(AVALON_MM_SQRT_BASE, 0));
            fix16_t len2 = IORD(AVALON_MM_SQRT_BASE, 1); 
            ALT_CI_CI_DIV(0, x2, len2);
            ALT_CI_CI_DIV(0, y2, len2);
            ALT_CI_CI_DIV(0, z2, len2);

            //while(IORD(AVALON_MM_SQRT_BASE, 0));
            fix16_t len3 = IORD(AVALON_MM_SQRT_BASE, 1); 
            ALT_CI_CI_DIV(0, x3, len3);
            ALT_CI_CI_DIV(0, y3, len3);
            ALT_CI_CI_DIV(0, z3, len3);

            values[3*i] = ALT_CI_CI_DIV(1, 0, 0);   
            values[3*i+1] = ALT_CI_CI_DIV(1, 0, 0); 
            values[3*i+2] = ALT_CI_CI_DIV(1, 0, 0); 

            values[3*(i+1)] = ALT_CI_CI_DIV(1, 0, 0); 
            values[3*(i+1)+1] = ALT_CI_CI_DIV(1, 0, 0);
            values[3*(i+1)+2] = ALT_CI_CI_DIV(1, 0, 0);

            values[3*(i+2)] = ALT_CI_CI_DIV(1, 0, 0);
            values[3*(i+2)+1] = ALT_CI_CI_DIV(1, 0, 0);
            values[3*(i+2)+2] = ALT_CI_CI_DIV(1, 0, 0);

            values[3*(i+3)] = ALT_CI_CI_DIV(1, 0, 0);
            values[3*(i+3)+1] = ALT_CI_CI_DIV(1, 0, 0);
            values[3*(i+3)+2] = ALT_CI_CI_DIV(1, 0, 0);
        }
	}

}
#endif
/*
for (uint32_t i=0; i<count;) {
	
		fix16_t x = values[3*i];
		fix16_t y = values[3*i+1];
		fix16_t z = values[3*i+2];

        fix16_t sum1 = fix16_add(ALT_CI_CI_MUL(y,y),ALT_CI_CI_MUL(z,z));
        fix16_t sum2 = fix16_add(ALT_CI_CI_MUL(x,x), sum1);

        IOWR ( AVALON_MM_SQRT_BASE , 0 , sum2 );
        while ( IORD ( AVALON_MM_SQRT_BASE , 0)); // Wait for sqrt result
        fix16_t len = IORD ( AVALON_MM_SQRT_BASE , 1); 

        ALT_CI_CI_DIV(0, x, len);
        ALT_CI_CI_DIV(0, y, len);
        ALT_CI_CI_DIV(0, z, len);

        values[3*i] = ALT_CI_CI_DIV(1, 0, 0);
		values[3*i+1] = ALT_CI_CI_DIV(1, 0, 0);
		values[3*i+2] = ALT_CI_CI_DIV(1, 0, 0);

	}


for (uint32_t i=0; i<count; i++) {
	
		fix16_t x = values[3*i];
		fix16_t y = values[3*i+1];
		fix16_t z = values[3*i+2];

		fix16_t len = fix16_sqrt(
			fix16_add(
				fix16_mul(x,x),
				fix16_add(
					fix16_mul(y,y),
					fix16_mul(z,z)
				)
			)
		);

		fix16_t x_norm = fix16_div(x,len);
		fix16_t y_norm = fix16_div(y,len);
		fix16_t z_norm = fix16_div(z,len);
		
		values[3*i] = x_norm;
		values[3*i+1] = y_norm;
		values[3*i+2] = z_norm;
	}
*/
/*
	fix16_t a = ALT_CI_CI_MUL(0x000a0000, 0x00010000);
	fix16_t b = ALT_CI_CI_MUL(0x000b0000, 0x00010000);
	fix16_t c = ALT_CI_CI_MUL(0x000c0000, 0x00010000);
	fix16_t d = ALT_CI_CI_MUL(0x000d0000, 0x00010000);
	fix16_t e = ALT_CI_CI_MUL(0x000e0000, 0x00010000);

	printf("mul: %lx, %lx, %lx, %lx, %lx\n", a, b, c, d, e);
	
	//printf("mul: %lx\n", a);
	//printf("mul: %lx\n", b);
	//printf("mul: %lx\n", c);
	//printf("mul: %lx\n", d);
	//printf("mul: %lx\n", e);
	
	ALT_CI_CI_DIV(0, 0x00040000, 0x00010000);
	printf("div: %lx\n", ALT_CI_CI_DIV(1, 0, 0));
	
	ALT_CI_CI_DIV(0, 0x00040000, 0x00010000);
	ALT_CI_CI_DIV(0, 0x000a0000, 0x00010000);
	ALT_CI_CI_DIV(0, 0x000b0000, 0x00010000);
	ALT_CI_CI_DIV(0, 0x000c0000, 0x00010000);
	ALT_CI_CI_DIV(0, 0x000d0000, 0x00010000);

	printf("div: %lx\n", ALT_CI_CI_DIV(1, 0, 0));
	printf("div: %lx\n", ALT_CI_CI_DIV(1, 0, 0));
	printf("div: %lx\n", ALT_CI_CI_DIV(1, 0, 0));
	printf("div: %lx\n", ALT_CI_CI_DIV(1, 0, 0));
	printf("div: %lx\n", ALT_CI_CI_DIV(1, 0, 0));
	
	
	fix16_t c;

	IOWR ( AVALON_MM_SQRT_BASE , 0 , 0x00010000);//1
	IOWR ( AVALON_MM_SQRT_BASE , 0 , 0x00040000);//2
	IOWR ( AVALON_MM_SQRT_BASE , 0 , 0x00090000);//3
	IOWR ( AVALON_MM_SQRT_BASE , 0 , 0x00100000);//4
	IOWR ( AVALON_MM_SQRT_BASE , 0 , 0x00190000);//5

	while ( IORD ( AVALON_MM_SQRT_BASE , 0)); // Wait for sqrt result
	c = IORD ( AVALON_MM_SQRT_BASE , 1);
	printf("sqrt: %lx\n", c);

	while ( IORD ( AVALON_MM_SQRT_BASE , 0)); // Wait for sqrt result
	c = IORD ( AVALON_MM_SQRT_BASE , 1); 
	printf("sqrt: %lx\n", c);

	while ( IORD ( AVALON_MM_SQRT_BASE , 0)); // Wait for sqrt result
	c = IORD ( AVALON_MM_SQRT_BASE , 1);
	printf("sqrt: %lx\n", c);

	while ( IORD ( AVALON_MM_SQRT_BASE , 0)); // Wait for sqrt result
	c = IORD ( AVALON_MM_SQRT_BASE , 1);
	printf("sqrt: %lx\n", c);


	while ( IORD ( AVALON_MM_SQRT_BASE , 0)); // Wait for sqrt result
	c = IORD ( AVALON_MM_SQRT_BASE , 1);
	printf("sqrt: %lx\n", c);
*/
