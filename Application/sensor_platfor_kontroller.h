typedef struct{
	//which sensor that was just plugged in (ie which sensor was detected)
	//if a sensor is disconnected, it sends "no sensor"
	char sens_type[100];
	//the sensors current data
	//if a sensor is disconnected, it sends 0
	// for Accelerometer, it sends x-axis acceleration, then y-axis, then z axis and then loops over it (ie x->y->z->x->y->z......)
	int32_t sens_data;
	//the touched pixel on the y-axis
	uint16_t touched_y;
	//the touched pixel on the y-axis
	uint16_t touched_x;
} update_image_obj;



void UI_INIT();


void UI_Change(update_img_obj data){

}
