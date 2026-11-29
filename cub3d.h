#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# include "libft/libft.h"
# include "gnl/get_next_line.h"
# include "minilibx-linux/mlx.h"

# define SIZE_X 800
# define SIZE_Y 600

#define PI 3.14159265359
#define ANGLE 60


typedef struct s_mapdata {
    // HARİTA VERİSİ
    char    **map;          // 2D char dizisi (haritanın kendisi)
    int     map_width;      // Haritanın maksimum genişliği
    int     map_height;     // Haritanın yüksekliği

    // OYUNCU (PLAYER) VERİSİ
    double  p_x;            // Oyuncunun başlangıç X koordinatı (grid üzerinde)
    double  p_y;            // Oyuncunun başlangıç Y koordinatı
    char    p_dir;          // Başlangıç yönü ('N', 'S', 'E', 'W')

    // DOKU (TEXTURE) YOLLARI
    char    *tex_no;        // Kuzey (North) texture dosya yolu (.xpm)
    char    *tex_so;        // Güney (South) texture dosya yolu
    char    *tex_we;        // Batı (West) texture dosya yolu
    char    *tex_ea;        // Doğu (East) texture dosya yolu

    // RENKLER (HEX FORMATINDA)
    //  haritada örneğin F 220,100,0 cinsinden verir. bunu hexadecimal forma dönüştür kagdass.
    int     floor_color;    // Zemin (Floor) rengi (Örn: 0xRRGGBB)
    int     ceiling_color;  // Tavan (Ceiling) rengi (Örn: 0xRRGGBB)
} t_mapdata;


typedef struct s_player {
    double x_pstion;
    double y_pstion;
    double view_dir; // Oyuncunun baktığı yön (Radyan cinsinden)
    double angle_rdn;   // Görüş alanı (Radyan cinsinden)
} t_player;


typedef struct s_vars
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
    t_player player;
    t_mapdata   map;
} t_vars;


int	close_window_cross(t_vars *var);
int	close_window_esc(int key, t_vars *var);
void	window_settings(t_vars *var, int x_len, int y_len);
void my_mlx_pixel_put(t_vars *var, int x, int y, int color);
void	render_background(t_vars *var);
void init_fake_data(t_mapdata *data);
void init_player_angles(t_player *p, t_mapdata *data);



#endif
