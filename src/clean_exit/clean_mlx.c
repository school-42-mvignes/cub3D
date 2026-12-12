/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_mlx.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/09 16:55:55 by lyaberge          #+#    #+#             */
/*   Updated: 2026/07/11 08:51:10 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cube.h"

/// @brief properly exits the program
/// @param game 
/// @return returns nothing, he use exit Function
int	exit_game(t_game *game, int exit_status)
{
	free_all_img(game);
	if (game->win && game->mlx)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		if (game->mlx)
			mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free_data_fd(&game->map);
	exit(exit_status);
}

/// @brief Free the images of the key display
/// @param game 
static void	free_key_img(t_game *game)
{
	t_bool_key	*b;
	int			i;

	b = &game->bool_key;
	i = 0;
	while (i < 11)
	{
		if (b->key_press[i].img_ptr && game->mlx)
			mlx_destroy_image(game->mlx, b->key_press[i].img_ptr);
		if (b->key_release[i].img_ptr && game->mlx)
			mlx_destroy_image(game->mlx, b->key_release[i].img_ptr);
		i++;
	}
}

/// @brief Free all mlx image
/// @param game 
void	free_all_img(t_game *game)
{
	t_texture	*texture;

	texture = &game->map.texture;
	if (game->img.img_ptr && game->mlx)
		mlx_destroy_image(game->mlx, game->img.img_ptr);
	if (texture->img[IS_NORTH].img_ptr && game->mlx)
		mlx_destroy_image(game->mlx, texture->img[IS_NORTH].img_ptr);
	if (texture->img[IS_SOUTH].img_ptr && game->mlx)
		mlx_destroy_image(game->mlx, texture->img[IS_SOUTH].img_ptr);
	if (texture->img[IS_WEAST].img_ptr && game->mlx)
		mlx_destroy_image(game->mlx, texture->img[IS_WEAST].img_ptr);
	if (texture->img[IS_EAST].img_ptr && game->mlx)
		mlx_destroy_image(game->mlx, texture->img[IS_EAST].img_ptr);
	if (texture->img[IS_DOOR].img_ptr && game->mlx)
		mlx_destroy_image(game->mlx, texture->img[IS_DOOR].img_ptr);
	free_anim(&game->left_hand, game);
	free_anim(&game->right_hand, game);
	free_anim(&game->phone, game);
	free_anim(&game->munch, game);
	free_anim(&game->mona, game);
	free_key_img(game);
}
