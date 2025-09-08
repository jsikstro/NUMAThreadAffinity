#define _GNU_SOURCE
#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>
#include <numa.h>

#include <unistd.h>
#include <sys/syscall.h>

static bool set_affinity_to_numa_node_pthread(int numa_id) {
  if (numa_available() == -1) {
    // NUMA not available
    return false;
  }

  struct bitmask *bm = numa_allocate_cpumask();
  if (!bm) {
    perror("numa_allocate_cpumask");
    return false;
  }

  // Populate the bitmask with cores belonging to the desired NUMA node
  if (numa_node_to_cpus(numa_id, bm) != 0) {
    numa_free_cpumask(bm);
    perror("numa_node_to_cpus");
    return false;
  }

  // Build cpu set out of the NUMA bitmask
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  for (int i = 0; i < bm->size; i++) {
    if (numa_bitmask_isbitset(bm, i)) {
      CPU_SET(i, &cpuset);
    }
  }

  // Free the NUMA bitmask
  numa_free_cpumask(bm);

  // Set the thread's affinity
  pthread_t thread = pthread_self();
  if (pthread_setaffinity_np(thread, sizeof(cpuset), &cpuset) != 0) {
    perror("pthread_set_affinity_np");
    return false;
  }

  return true;
}

static bool set_affinity_to_numa_node_sched(int numa_id) {
  if (numa_available() == -1) {
    // NUMA not available
    return false;
  }

  struct bitmask *bm = numa_allocate_cpumask();
  if (!bm) {
    perror("numa_allocate_cpumask");
    return false;
  }

  // Populate the bitmask with cores belonging to the desired NUMA node
  if (numa_node_to_cpus(numa_id, bm) != 0) {
    numa_free_cpumask(bm);
    perror("numa_node_to_cpus");
    return false;
  }

  // Build cpu set out of the NUMA bitmask
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  for (int i = 0; i < bm->size; i++) {
    if (numa_bitmask_isbitset(bm, i)) {
      CPU_SET(i, &cpuset);
    }
  }

  // Free the NUMA bitmask
  numa_free_cpumask(bm);

  // Set the thread's affinity
  pid_t tid = syscall(SYS_gettid);
  if (sched_setaffinity(tid, sizeof(cpuset), &cpuset) != 0) {
    perror("pthread_set_affinity_np");
    return false;
  }

  return true;
}

static bool set_affinity_to_numa_node_libnuma(int numa_id) {
  if (numa_available() == -1) {
    // NUMA not available
    return false;
  }

  struct bitmask *bm = numa_allocate_cpumask();
  if (!bm) {
    perror("numa_allocate_cpumask");
    return false;
  }

  // Populate the bitmask with cores belonging to the desired NUMA node
  if (numa_node_to_cpus(numa_id, bm) != 0) {
    numa_free_cpumask(bm);
    perror("numa_node_to_cpus");
    return false;
  }

  pid_t tid = syscall(SYS_gettid);
  if (numa_sched_setaffinity(0, bm) != 0) {
    numa_free_cpumask(bm);
    perror("numa_sched_setaffinity");
    return false;
  }

  numa_free_cpumask(bm);

  return true;
}

static void print_current_affinity() {
  cpu_set_t cpuset;
  CPU_ZERO(&cpuset);
  if (pthread_getaffinity_np(pthread_self(), sizeof(cpuset), &cpuset) != 0) {
    perror("pthread_getaffinity_np");
    exit(1);
  }

  printf("Set returned by pthread_getaffinity_np() contained:\n");
  for (size_t j = 0; j < CPU_SETSIZE; j++) {
    if (CPU_ISSET(j, &cpuset))  {
      printf("    CPU %zu\n", j);
    }
  }
}

static void print_current_cpu() {
  printf("Running on CPU/core: %d\n", sched_getcpu());
}

int main() {
  print_current_cpu();
  //set_affinity_to_numa_node_pthread(0);
  set_affinity_to_numa_node_sched(0);
  //set_affinity_to_numa_node_libnuma(0);
  print_current_cpu();
  print_current_affinity();

  return 0;
}
