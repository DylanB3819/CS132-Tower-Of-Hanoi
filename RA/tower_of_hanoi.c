#include "dynamixel.h"
#include <stdio.h>
#include <time.h>
#include <unistd.h>



void move_to_location(int connection, unsigned char id,
			unsigned char loc_h, unsigned char loc_l) {

	unsigned char cs = ~ ( id + 0x07 + 0x03 + 0x1e + loc_l + loc_h +
				0x30 + 0x00);

	unsigned char arr[] = { 0xff, 0xff, id, 0x07, 0x03, 0x1e, loc_l,
                                       loc_h, 0x30, 0x00, cs };

	int buff_len = 100;
	unsigned char buff[buff_len];

	int bytes_read = write_to_connection(connection,arr,11,buff,buff_len);

}

void wait_until_done(int connection, unsigned char id) {
	usleep(2000000);
}

void full_reset_position(int connection) {
	move_to_location(connection,5,0x01,0xff);
	wait_until_done(connection,5);

	move_to_location(connection,1,0x01,0xff);
	move_to_location(connection,2,0x01,0xff);
	move_to_location(connection,3,0x01,0xff);
	move_to_location(connection,4,0x01,0xff);
	wait_until_done(connection,4);
}



void straighten_motors(int connection) {
	move_to_location(connection,2,0x01,0xff);
	move_to_location(connection,3,0x01,0xff);
	move_to_location(connection,4,0x01,0xff);
    wait_until_done(connection,4);
}


void partial_reset(int connection) {
	move_to_location(connection,2,0x01,0x88);
	move_to_location(connection,3,0x01,0x85);
	move_to_location(connection,4,0x01,0x00);
    wait_until_done(connection,4);
}


void pick_up_block(int connection, unsigned char positions[], unsigned char rotation) {
	move_to_location(connection,1,0x01, rotation);
	wait_until_done(connection,1);
	move_to_location(connection,2,0x01, positions[0]);
	wait_until_done(connection,2);
	move_to_location(connection,3,0x01, positions[1]);
	wait_until_done(connection,3);
	move_to_location(connection,4,0x01, positions[2]);
	wait_until_done(connection,4);
	move_to_location(connection,5,0x01, positions[3]);
    wait_until_done(connection,5);
	
    partial_reset(connection);
	move_to_location(connection,1,0x01,0xff);
    wait_until_done(connection,1);
}


void place_block(int connection, unsigned char positions[], unsigned char rotation) {
	move_to_location(connection,1,0x01, rotation);
	wait_until_done(connection,1);
    move_to_location(connection,4,0x01, positions[2]);
	wait_until_done(connection,4);
	move_to_location(connection,3,0x01, positions[1]);
	wait_until_done(connection,3);
	move_to_location(connection,2,0x01, positions[0]);
	wait_until_done(connection,2);
	move_to_location(connection,5,0x01, 0xff);
    wait_until_done(connection,5);
	
	partial_reset(connection);
	move_to_location(connection,1,0x01,0xff);
    wait_until_done(connection,1);
}


int main(int argc, char* argv[]) {

	unsigned char vertical_positions[][4] = {{0x00, 0xa0, 0x00, 0x37},
								  	   {0x44, 0x4a, 0x2b, 0x37},
								       {0x5c, 0x4e, 0x0e, 0x37}};

	unsigned char rotation[] = {0xff, 0xb8, 0x77};

	int connection = open_connection("/dev/ttyUSB0",B1000000);

    full_reset_position(connection);
    sleep(2);

	// start
	
	pick_up_block(connection, vertical_positions[2], rotation[0]);
    place_block(connection, vertical_positions[0], rotation[2]);
	
	pick_up_block(connection, vertical_positions[1], rotation[0]);
    place_block(connection, vertical_positions[0], rotation[1]);

	pick_up_block(connection, vertical_positions[0], rotation[2]);
    place_block(connection, vertical_positions[1], rotation[1]);
    
	pick_up_block(connection, vertical_positions[0], rotation[0]);
    place_block(connection, vertical_positions[0], rotation[2]);

	pick_up_block(connection, vertical_positions[1], rotation[1]);
    place_block(connection, vertical_positions[0], rotation[0]);
	
	pick_up_block(connection, vertical_positions[0], rotation[1]);
    place_block(connection, vertical_positions[1], rotation[2]);

	pick_up_block(connection, vertical_positions[0], rotation[0]);
    place_block(connection, vertical_positions[2], rotation[2]);

	full_reset_position(connection);
	
	return 0;

}