# Resources

## Slack threads

- [Cub3d: fix leaks](https://42born2code.slack.com/archives/CN9RHKQHW/p1770319934236359?thread_ts=1770319718.253829&cid=CN9RHKQHW)
- [Something about minirt](https://42born2code.slack.com/archives/C08E2BTERPE/p1770951006838069)

# TODO

## Prio 1

- [ ] Test: All error messages
- [ ] Makefile: Fix relinking

## Prio 2

- [ ] Review everything
- [ ] Test: Valgrind (test all errrors)
- [ ] Test: Linux

## Prio 3

- [ ] Evaluation: cleanup repo, TODOs, norminette, README (final pass esp. architecture)
- [ ] Fix tearing
- [ ] Check slack threads
- [ ] Check window minimization. If it does not work: `int on_expose(t_cub *cub) { cub->need_redraw = 1;	return (0); }`
