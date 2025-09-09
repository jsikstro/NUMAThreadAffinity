# NUMA Thread Affinity

Short example on how to set the affinity of a pthread to a specific NUMA node. This works by getting a bitmask from libnuma containing the CPUs that are connected to a specific NUMA node. The bitmask can then be used to set the affinity of a thread using either `pthread_setaffinity_np`, `sched_setaffinity` or `numa_sched_setaffinity` (there may be other ways as well). Under the hood, `numa_sched_setaffinity` calls and returns the same values as `sched_setaffinity`.

The bitmask from libnuma can be converted to a `cpu_set_t`, which can be passed to `pthread_setaffinity_np` or `sched_setaffinity`. `pthread_setaffinity_np` takes in a `pthread_t` handle while `sched_setaffinity` takes in a `pid_t` id. 

Using [`numa_sched_setaffinity`](https://man7.org/linux/man-pages/man3/numa.3.html) from libnuma doesn't require you to create a `cpu_set_t`, and you can instead call it just like calling `sched_setaffinity`, but with the NUMA bitmask instead.

Setting the affinity will cause the thread to migrate to a core on that affinity list if not already running on one. From the manpages:

[pthread_setaffinity_np(3)](https://man7.org/linux/man-pages/man3/pthread_setaffinity_np.3.html):
> The pthread_setaffinity_np() function sets the CPU affinity mask of the thread thread to the CPU set pointed to by cpuset.  If the call is successful, and the thread is not currently running on one of the CPUs in cpuset, then it is migrated to one of those CPUs.

[sched_setaffinity(2)](https://man7.org/linux/man-pages/man2/sched_setaffinity.2.html):
>  If the thread specified by pid is not currently running on one of the CPUs specified in mask, then that thread is migrated to one of the CPUs specified in mask.

## Example

```bash
$ gcc -lnuma -lpthread main.c
$ ./a.out
Running on CPU/core: 11
Running on CPU/core: 17
Set returned by pthread_getaffinity_np() contained:
    CPU 0
    CPU 1
    CPU 2
    CPU 3
    CPU 4
    CPU 5
    CPU 6
    CPU 7
    CPU 16
    CPU 17
    CPU 18
    CPU 19
    CPU 20
    CPU 21
    CPU 22
    CPU 23
```

