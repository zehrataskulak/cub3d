#include "cub3d.h"

void init_player_angles(t_player *p, t_mapdata *data)
{
    p->x_pstion = data->p_x;
    p->y_pstion = data->p_y;
    p->angle_rdn = ANGLE * (PI / 180);
    
    if(data->p_dir == 'E')
        p->view_dir = 0;
    else if(data->p_dir == 'S')
        p->view_dir = PI / 2.0;
    else if(data->p_dir == 'W')
        p->view_dir = PI;
    else
        p->view_dir = 3.0 * PI / 2.0;
}