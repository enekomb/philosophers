# philosophers

**Everybody wants to eat and there are not enough forks.**

42 Urduliz · June 2024 · Solo · C, threads and mutexes

## The brief

Some philosophers sit at a round table. Between each two there is one fork, and it takes two to eat. They eat, sleep and think, and if
one spends too long without eating, they die. They cannot speak to each other.

Each philosopher is a thread and each fork a mutex. It is the classic problem of programs that do several things at once and share
what they use.

## My solution

1. **Nobody blocks the table.** If everybody took the fork on their left first, all would have one and wait for ever for the other. The
   even ones start with the right one, and that circle cannot close.
2. **Nobody jumps the queue.** With an odd number, somebody always has to wait two turns. Whoever has just eaten thinks a little
   longer and leaves room.
3. **Somebody watches.** The main thread looks at the clock every millisecond. A death is told less than 10 ms later, and after it
   nobody says anything else.
4. **Nothing shared is touched without permission.** ThreadSanitizer, which looks for exactly that, finds nothing.

## Try it

```bash
git clone https://github.com/enekomb/philosophers.git
cd philosophers
make
./philo 5 800 200 200 7
```

The numbers are: philosophers, milliseconds without eating until they die, how long they eat, how long they sleep and, if you like,
how many meals until the end. Without the last one they go on until somebody dies, or until `Ctrl+C`.

| Try | What happens |
|---|---|
| `./philo 5 800 200 200 7` | Everybody eats 7 times |
| `./philo 4 310 200 100` | One dies: there is no time for two turns |
| `./philo 1 800 200 200` | It dies with one fork in its hand |

`make test` runs 12 dinners, with up to 200 philosophers, and follows what they say to check that two neighbours never eat at the same
time. It needs Python 3 and takes about 10 seconds.

| System | What you need |
|---|---|
| Linux | `sudo apt install build-essential git python3` on Debian or Ubuntu |
| macOS | `xcode-select --install` |
| Windows | [WSL](https://learn.microsoft.com/windows/wsl/install), and then the same as on Linux |

## The code

```
main.c           Reads the arguments and serves the dinner
read_settings.c  Checks the arguments
table.c          Forks, seats and threads
philosopher.c    The life of each one: eat, sleep and think
monitor.c        Watches who dies and whether all have eaten
clock.c          The time, and waiting without oversleeping
test/            Follows the dinners and checks the rules
```

---

After handing it in I have gone over it with the help of AI (Claude Code): it used to read the time of the last meal while another thread was changing it. If you are at 42, read it to understand it, but
write your own: that is what the project is for.

[MIT](LICENSE) · Eneko Muñoz Bordona
