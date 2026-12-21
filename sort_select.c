#include "push_swap.h"

void	sort_select(t_ps *ps)
{
	while (!is_sorted(&ps->a))
	{
		rotate_to_top(ps, 1, find_pos(&ps->a, ps->b.size));
		exec_op(ps, PB);
	}
	while (ps->b.size > 0)
		exec_op(ps, PA);
}
