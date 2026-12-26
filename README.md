# Background
The current repository is originally the first project to be implemented using Git after my first study of Git on the 3rd of October 2026. However, due to some other works and the prioritization of C at that time, it ends up being delayed until the 27th of November 2026 and being the second project that implements Git. For now, I am studying Reinforcement Learning (RL) for my current research from the book by Sutton and Barto Second Edition, *Reinforcement Learning: An Introduction* (2018), and this repository is for Chapter 2 of the book, which focuses on the multi-armed bandit. Specifically, Chapter 2 focuses on the k-armed testbed in general. It is quite fun to work in this repository, as I encounter some difficulties and some new tools to use for my true aim into system programming other than Git.

# Problem Description
The k-armed testbed is first introduced in Section 2.3 of the book, titled *The 10-armed Testbed*, to statistically assess the effectiveness of the methods described in the book. This problem consists of 2000 randomly generated k-armed bandit problems with $k = 10$, each problem differing from the others. For each bandit problem, the true value $q_*(a), a = 1,...,k$ is randomly generated from the standard normal distribution $\mathcal{N}(0,1)$, unless otherwise stated. The actual reward $R_t$ received by the agent is constructed to be $\mathcal{N}(q_*(A_t), 1)$ when the agent takes action $A_t \in \{1,...,k\}$ at time $t$. For any learning method, we measure the performance metrics, consisting of average reward, cumulative reward and the percentage of optimal action being taken by the agent, over 1000 time steps when applied to one bandit problem, unless otherwise stated.

The methods being discussed in Chapter 2 of the book are as follows:

1. Greedy
2. $\epsilon$-greedy
3. Constant Step Size for nonstationary problem
4. Optimistic Initial Value
5. Upper Confidence Bound (UCB)
6. Gradient Bandit using numerical preferences

The bandit problem considered here is nonassociative, meaning that there is only a single situation, so the agent does not need to associate different actions with different states. In an associative (contextual) bandit, the best action depends on the state, although the action still does not affect the next state. When actions also affect future states, we arrive at the full reinforcement learning problem. Recall for the readers the interaction between agent and environment as shown in the figure below, which affects its estimation and selection for policy $\pi(s)$, as it is useful to know the overall picture of it. 

![General RL Framework](figures/General_RL_Framework.png)

# Methodology
To simulate the k-armed testbed, the author writes the code in C (the language that is so loved by the author right now). The results have been validated against the book where a reference figure exists, as shown in the Result section. To support the author's aim to go into cybersecurity, tests for memory leaks and heap buffer overflows are made, using the AddressSanitizer from GCC. The author also uses GDB, as segfaults appeared so often in the code back then. Lastly, `perf stat` and `perf record` are also used to assess the performance of the code. All codes are run using an AMD Ryzen 7 7435HS CPU. The results are exported from C into csv files and visualized using the Jupyter notebook `visualization.ipynb` in this repository. All operations, such as building object files, executables and assembly codes, debugging, and performance measurement, are written in the makefile in this repository. Note that the performance measurement here is not the same as the one in the problem description, where the former measures the performance of the C code, such as branch misses and L1 cache accesses, while the latter measures the effectiveness of the methods being used in the k-armed bandit.

Keen readers might spot the `Libraries/test/` folder, and there is a reason for it. Before the current Git project, the author had previously implemented an individual code for the current project, for which the author feels that it is troublesome to include the `<math.h>` standard header file (Yeah, it is kinda funny) and implements his own math functions. The code ran too slow at that time, and increasing the number of runs a little might require more than an hour for the code to complete. After being tested in the current test folder, it is found out that the custom math functions are no better than the ones in the standard library, and the author gives up on them.

Lastly, if readers feel like the current repository and the current structure are quite messy, the author is looking forward to feedback from the community, as the author also desires to learn more about software engineering autodidactically, apart from system programming and cybersecurity.

# Project Structure
The structure of the current project can be seen in the tree graph below, with the depth limit being 2.

```
.
├── assembler/
│   ├── debug/
│   └── release/
│
├── build/
│   ├── debug/
│   └── release/
│
├── Exercise11.c
│
├── figures/
│   ├── Exercise11.png
│   ├── Exercise11_Present.png
│   ├── General_RL_Framework.png
│   ├── Section10.png
│   ├── Section10_Present.png
│   ├── Section10_Reference.png
│   ├── Section3_Present.png
│   ├── Section3_Reference.png
│   ├── Section5_Present.png
│   ├── Section6_Present.png
│   ├── Section6_Reference.png
│   ├── Section7_Present.png
│   ├── Section7_Reference.png
│   ├── Section8_Present.png
│   └── Section8_Reference.png
│
│
├── Libraries/
│   ├── Bandit.h
│   ├── Learning.c
│   ├── Learning.h
│   ├── Setup.h
│   └── test/
│
├── Outputs/
│   ├── Exercise11/
│   ├── Section10/
│   ├── Section3/
│   ├── Section5/
│   ├── Section6/
│   ├── Section7/
│   └── Section8/
│
├── makefile
├── README.md
├── Section10.c
├── Section3.c
├── Section5.c
├── Section6.c
├── Section7.c
├── Section8.c
└── visualization.ipynb
```

To run the code, please proceed to the `makefile` presented in this repository. Note that the user can only modify the makefile variables `FILENAME_TARGET`, `DEBUG` and `OUTPUT_ASM`. Other variables are accompanied by `override` keyword to prevent user to change them in the terminal, even though the user can delete the keyword if desired. In the next section when presenting results, the file and figure names will follow the book's section numbers, not the README headings here. 

# Result
There are an overall of 7 problems to be coded and compared. They will be mentioned more in their respective subsections

## 1. Figure 2.2 : Greedy and $\epsilon$-Greedy
Figure 2.2 is first presented in Section 2.3 to compare the performance between greedy and $\epsilon$-greedy action. In particular, there are 3 models which performance metrics are to be compared :
1. Greedy action ($\epsilon = 0$)
2. $\epsilon$-greedy with $\epsilon = 0.01$
3. $\epsilon$-greedy with $\epsilon = 0.1$

The comparison between the present result and Figure 2.2 can be seen in the figures below
<p align="center">
  <img src="figures/Section3_Present.png" width="55%">
  <img src="figures/Section3_Reference.png" width="40%">
</p>

<p align="center">
  <em>Left: Present | Right: Reference (Figure 2.2)</em>
</p>

Both performance metrics (average reward and percentage of optimal action) between present and Figure 2.2 can be seen to exhibit similar trends, by first rising sharply before either plateauing or still rising but with much lower slope. We can also see that Model 3 has a higher percentage for optimal action compared to Model 1 and Model 2, as Model 3 explores more frequently, but not too much, on the search of optimal action to be exploited later on. However, it should be noted that it does not mean that higher $\epsilon$ can be translated directly to higher percentage of optimal action, primarily due to the tradeoff between exploration and exploitation. When $\epsilon$ gets higher, the agent explores too often (random search) such that the exploitation gets less frequent, thus lower average and cumulative reward. If the readers here think that I am mentioning this as a hypothesis, please refer to the subsection involving Figure 2.6. 

Comparing them numerically, point by point, will require the author to plot both present and reference result in a single graph, which involves picking the value one by one in plot digitizer. Obviously, the author is too lazy to do this kind of work, viewing it as unproductive and AIs are suited for this kind of work, if it does not consume too many tokens. Therefore, we will not be doing that here. However, we will only compare the value of optimal action and average reward at the last time step (time step = 1000). Here is the table for the comparison, with the reference data is taken by using plot digitizer. 

| Metric | Version | Model 1 | Model 2 | Model 3 |
|---|---|---:|---:|---:|
| Average Reward | Present | 0.979 | 1.295 | 1.334 |
| Average Reward | Reference | 1.056 | 1.308 | 1.410 |
| Optimal Action (%) | Present | 35.4 | 59.95 | 80.25 |
| Optimal Action (%) | Reference | 36.3 | 54.43 | 82.66 |

Numerically speaking, we can say that the present results are close to each other, with relative error of at max of 10%. The discrepancy may be caused due to numerous factors, with the clearest one being the plot digitizer itself. One factor worth mentioning is on the average between obtained reward and optimal action. Since we are inferring population property from sample through sample average as the unbiased estimator, note that if $\sigma$ is the standard deviation in the population, then the standard error, the amount of variation in sample average, can be found to be $\sigma/\sqrt{n}$. For $n = 2000$, the standard error should be $\sigma \times 0.02236$. However, since the estimation $\hat{\sigma}$ of $\sigma$ is not given by the book, this may stay as a plausible hypothesis. 

## 2. Exercise 2.5 : Nonstationary and $\epsilon$-Greedy
The readers can go into the book for the exact statement of the Exercise 2.5. To summarize, the true action value $q_*(a)$ is first set to be equal, and the author sets them to be 0. Over time, the increment happens with distribution $\mathcal{N} (0, 0.01)$, meaning that the true action value follows the common random walk stochastic process, over longer run of 10000 steps. The methods to be considered here, as interpreted by the author, are : 
1. $\epsilon$-greedy with sample average and $\epsilon = 0.1$
2. $\epsilon$-greedy with step size $\alpha = 0.1$ and $\epsilon = 0.1$ 

The result, over 2000 independent runs, can be seen in the graph below.
<p align="center">
  <img src="figures/Section5_Present.png" width="90%">
</p>

By visual inspection, the constant step-size agent (Model 2) ends at 76.7% optimal action, compared to 47.0% for the sample-average agent (Model 1). Both agents use $\epsilon = 0.1$, so they explore at the same rate and differ only in how they estimate the action values. Model 1 gives the same weight, $1/n$, to every observed reward of an action, where $n$ is the number of times that action has been selected. In other words, a reward collected long ago still contributes as much to the estimate as the most recent one, even though the true value may have drifted since then. Model 2, on the other hand, gives higher weight to recent rewards and lower weight to older ones. For step size $0 < \alpha \leq 1$, after an action has been selected $n$ times, the weight of its $i$-th reward $R_i$ is $\alpha (1-\alpha)^{n-i}$ and the weight of the initial estimate $Q_1$ is $(1-\alpha)^n$. Model 2 can therefore follow the changes in the true values, while Model 1 responds to them more and more slowly as $n$ grows.

Numerically, at time step 10000, the average reward and optimal action are 1.119 and 47.0% for Model 1, and 1.342 and 76.7% for Model 2, a difference of 0.223 in average reward and 29.7 percentage points in optimal action. The optimal action curve of Model 1 is nearly flat over the second half of the simulation, while that of Model 2 is still slowly rising. The average reward of both agents keeps increasing, which is expected because the random walks spread the true values apart over time, so the value of the best action tends to grow. Note that with $\epsilon = 0.1$ and 10 actions, neither agent can be expected to exceed 91% optimal action.

## 3. Figure 2.3 : Optimistic Initial Value (Greedy) and $\epsilon$-Greedy
Figure 2.3 is presented in Section 2.6 for the comparison between the performance of optimistic agent and $\epsilon$-greedy agent. In particular, there are 2 models which performance metrics are to be compared :
1. Optimistic Greedy action ($Q_1 = 5, \alpha = 0.1$)
2. Realistic, $\epsilon$-greedy ($\epsilon = 0.1, \alpha = 0.1$)

The comparison between the present result and Figure 2.3 can be seen in the figures below
<p align="center">
  <img src="figures/Section6_Present.png" width="40%">
  <img src="figures/Section6_Reference.png" width="52%">
</p>

<p align="center">
  <em>Left: Present | Right: Reference (Figure 2.3)</em>
</p>

Visually speaking, the optimistic agent ($Q_1 = 5$, $\epsilon = 0$) does not rise smoothly like the $\epsilon$-greedy agent. Its percentage of optimal action stays at about 10% for the first 10 time steps, jumps sharply at time step 11 to about 43%, falls back quickly towards 10%, and keeps oscillating with decreasing amplitude before it settles into a slow climb. This is the spike that Exercise 2.6 asks about, and it can be explained from the perspective of the agent, which only has its estimated value function.

At the beginning, all estimates are equal to $Q_1 = 5$, which is far above every true value. Each pull moves the estimate of the chosen action down towards the reward received, so the pulled action falls below every untried action and the greedy agent is forced to move on to an untried one. Over the first 10 time steps, the agent therefore pulls every action exactly once, in a random order. Since the optimal action can land at any of the 10 positions with equal chance, its share is about 10% at each of these steps. At time step 11, the estimate of each action is based on the single reward it gave, and the greedy agent takes the one with the highest first reward. The reward is the true value plus noise, so the optimal action is more likely to give the highest first reward, which explains the spike. However, the signal is noisy, and the spike reaches only about 43%, meaning that the pick is still wrong more often than right.

The spike does not stay because every estimate is still above any true value, so every pull is a disappointment, including the pull of the optimal action. The action taken at time step 11 drops below the others, and the agent moves on to the action with the second highest first reward, then the third, and so on, until the cycle of disappointment finishes. This second sweep, ordered by the first reward, is why the optimal action decays gradually from the spike instead of dropping to 10% at once, and the repeated sweeps are what produce the oscillation. The oscillation fades because the order of the sweep gets scrambled by the noise in the rewards, and the sweep ends when the remaining optimism becomes smaller than the real differences between the actions. This depends directly on the initial value: the larger $Q_1$ is, the larger the drop per pull, the less the order is scrambled, and the longer the oscillation lasts. The author tested this hypothesis with $Q_1 = 50$, and the unpublished result confirms it.

Lastly, this answers why averaging over 2000 runs does not remove the spikes. At time step 11, every run is at the same stage of the sweep (all actions have been pulled exactly once), so the spike is a function of the time step and not a sampling noise. The $\epsilon$-greedy agent has no such common stage, since its randomness is independent in every run, which is why its curve is smooth. 

Numerically speaking, both optimistic graphs can be seen to oscillate around 10% at the first 10 time steps, with the reasons explained in the previous paragraphs. Figure 2.3 peaks at approximately 42% at time step 11 and ends at 86.66% while the present simulation peaks at 43% at time step 11 and ends at 86.25%, extremely close to each other. The relative errors between them are calculated to be at max of 2.4%. For the $\epsilon$-greedy agent (Model 2), Figure 2.3 ends at 75% and present simulation ends at 76.65%, differing only 2.2%. 

## 4. Figure 2.4 : UCB and $\epsilon$-Greedy
Figure 2.4 is presented in Section 2.7 for the comparison between the performance of UCB agent and $\epsilon$-greedy agent. In particular, there are 2 models which performance metrics are to be compared :
1. UCB $c = 2$
2. Realistic, $\epsilon$-greedy ($\epsilon = 0.1$)

The comparison between the present result and Figure 2.4 can be seen in the figures below
<p align="center">
  <img src="figures/Section7_Present.png" width="40%">
  <img src="figures/Section7_Reference.png" width="52%">
</p>

<p align="center">
  <em>Left: Present | Right: Reference (Figure 2.4)</em>
</p>

Visually speaking, the UCB agent ($c = 2$) shows a sharp spike in the percentage of optimal action at time step 11, in the same way as the optimistic agent in Exercise 2.6. According to the simulation output, the percentage of optimal action is 10.15% at time step 10, jumps to 42.65% at time step 11 (time index 10), and falls back to 33.15% at time step 12.

The mechanism is the same early-step structure as the optimistic agent. By time step 11, every action has been pulled exactly once, so $N_t(a) = 1$ for all actions, and the confidence bonus $c\sqrt{\ln t / N_t(a)}$ is identical across actions and cancels. UCB then reduces to picking the action with the best single first reward, which is the same as the optimistic greedy agent, and this explains the same spike of about 43% at time step 11. The signal is still noisy, so the pick is wrong more often than right.

At time step 12, the action that was just pulled has $N_t(a) = 2$, so its bonus shrinks by a factor of $\sqrt{2}$, which is a reduction of about 0.9 at $c = 2$. This is comparable to the gaps between the actions, so the action is often passed over, and this explains the fall after the spike. However, unlike the optimistic agent, the curve does not collapse to the chance level.

The height of the spike at time step 11 does not depend on $c$, since the bonuses cancel. What changes with $c$ is the fall afterward. When the author tested $c = 1$, the spike became less prominent, because the curve falls back less after time step 11, so the spike looks smaller relative to what follows.

Numerically speaking, it is expected for Model 1 to start from 10% optimal action, with the same reasons in optimistic initial value. The spikes of Model 1 (UCB) is observed at time step 11 with average reward of 1.1 and optimal action percentage of 42.65% while the average reward of Model 2 at the same time step is 0.77 with optimal action percentage of 30.55% in present simulation. In Figure 2.4, the average reward is 1.077 for Model 1 and approximately 0.8 for Model 2, as it is being blocked by the graph of Model 1. At the end of the time step, Model 1 ends 1.51 (present) and 1.5 (reference) and Model 2 ends at 1.346 (present) and 1.36 (reference). The relative error between them are only 0.6% (Model 1) and 1% (Model 2).

## 5. Figure 2.5 : Gradient Bandit, with and without Benchmark
Figure 2.5 is presented in Section 2.8 for the comparison between the performance of gradient bandits, with and without benchmark (baseline) with different step size values $\alpha$. In particular, there are 4 models which performance metrics are to be compared :
1. Gradient bandit with benchmark and step size $\alpha = 0.1$
2. Gradient bandit without benchmark and step size $\alpha = 0.1$
3. Gradient bandit with benchmark and step size $\alpha = 0.4$
4. Gradient bandit without benchmark and step size $\alpha = 0.4$

The comparison between the present result and Figure 2.5 can be seen in the figures below
<p align="center">
  <img src="figures/Section8_Present.png" width="44%">
  <img src="figures/Section8_Reference.png" width="52%">
</p>

<p align="center">
  <em>Left: Present | Right: Reference (Figure 2.5)</em>
</p>

The trend and the order for each model matches the one in Figure 2.5. Numerically, the value of the percentage of the optimal action can be seen in the table below. 
| Model | Present | Reference | Relative Error (%) |
|---|---:|---:|---:|
| Model 1 | 85.60 | 84.711786 | 1.0485 |
| Model 2 | 47.00 | 47.869675 | 1.8168 |
| Model 3 | 73.75 | 73.433590 | 0.4309 |
| Model 4 | 25.75 | 27.067670 | 4.8681 |

Personally the author has not really understood the reason of the current trend and order, but the author has a certain hypothesis on it but prefer not to share it for now. 

## 6. Figure 2.6 : Summary for all methods 
Figure 2.6 is presented in Section 2.10 to compare the performance of entire methods. In particular, there are 4 categories of models which performance metrics are to be compared :
1. $\epsilon$-greedy with $\epsilon = 1/128, 1/64, 1/32, 1/16, 1/8$ and $1/4$.
2. Optimistic Initial Values with $Q_0 = 0.25, 0.5, 1, 2$ and $4$.
3. Upper Confidence Bound (UCB) with $c = 1/16, 1/4, 1/2, 1, 2$ and $4$.
4. Gradient Bandit with $\alpha = 1/32, 1/16, 1/8, 1/4, 1/2, 1, 2$ and $3$.
The numbering for each method follows the order for which they are introduced.

The author still generates the entire average reward, cumulative reward and optimal action. It is quite messy, but the author will still present it here for those who want to look at it. 
<p align="center">
  <img src="figures/Section10.png">
</p>

The comparison between the present result and Figure 2.6 can be seen in the figures below
<p align="center">
  <img src="figures/Section10_Present.png" width="36%">
  <img src="figures/Section10_Reference.png" width="55%">
</p>

The numerical result can be seen in these tables for which the maximum relative error is approximately 3.2%
### 1. ε-Greedy

| Parameter (ε) | Reference | Present | Relative Error (%) |
|---:|---:|---:|---:|
| 1/128 | 1.140 | 1.175754 | 3.1363 |
| 1/64 | 1.240 | 1.230342 | 0.7788 |
| 1/32 | 1.290 | 1.298374 | 0.6492 |
| 1/16 | 1.310 | 1.322695 | 0.9691 |
| 1/8 | 1.270 | 1.274592 | 0.3616 |
| 1/4 | 1.100 | 1.112045 | 1.0950 |

### 2. Optimistic Initial Values

| Parameter (Q₀) | Reference | Present | Relative Error (%) |
|---:|---:|---:|---:|
| 0.25 | 1.310 | 1.324161 | 1.0810 |
| 0.50 | 1.380 | 1.410942 | 2.2422 |
| 1 | 1.430 | 1.452301 | 1.5595 |
| 2 | 1.390 | 1.407801 | 1.2806 |
| 4 | 1.310 | 1.323016 | 0.9936 |

### 3. Upper Confidence Bound (UCB)

| Parameter (c) | Reference | Present | Relative Error (%) |
|---:|---:|---:|---:|
| 1/16 | 1.390 | 1.411138 | 1.5207 |
| 1/4 | 1.440 | 1.442565 | 0.1781 |
| 1/2 | 1.470 | 1.480088 | 0.6862 |
| 1 | 1.460 | 1.476598 | 1.1369 |
| 2 | 1.380 | 1.388294 | 0.6010 |
| 4 | 1.160 | 1.164281 | 0.3691 |

### 4. Gradient Bandit

| Parameter (α) | Reference | Present | Relative Error (%) |
|---:|---:|---:|---:|
| 1/32 | 1.080 | 1.091685 | 1.0819 |
| 1/16 | 1.270 | 1.277125 | 0.5610 |
| 1/8 | 1.360 | 1.368602 | 0.6325 |
| 1/4 | 1.380 | 1.407161 | 1.9682 |
| 1/2 | 1.360 | 1.381426 | 1.5754 |
| 1 | 1.270 | 1.280591 | 0.8340 |
| 2 | 1.110 | 1.143227 | 2.9934 |
| 3 | 1.010 | 1.019271 | 0.9189 |

## 7. Extension to Figure 2.6 (Exercise 2.11 is not completed)
This is the last result to be presented. Exercise 2.11 asks for a Figure 2.6 style parameter study on the nonstationary testbed over 200000 time steps, including constant step-size $\epsilon$-greedy with $\alpha = 0.1$. The author's computer gives a segfault at 200000 time steps, but not at 1000, for the whole 32 models. AddressSanitizer shows that the cause is a stack overflow in `RunSimulation`:

```text
==24376==ERROR: AddressSanitizer: stack-overflow on address 0x7fff01a4c0c8 (pc 0x61c4a920a205 bp 0x7fff032b6230 sp 0x7fff01a4c0d0 T0)
    #0 0x61c4a920a205 in RunSimulation /mnt/d/Document/Itb/OTODIDAK/Reinforcement Learning/Chapter 2/Bandit Problem Project/Exercise11.c:148
    #1 0x61c4a920975b in main /mnt/d/Document/Itb/OTODIDAK/Reinforcement Learning/Chapter 2/Bandit Problem Project/Exercise11.c:116
    #2 0x75a543c35ca7  (/lib/x86_64-linux-gnu/libc.so.6+0x29ca7) (BuildId: c495b62edadd6c356265942ec1282d98058a7b41)
    #3 0x75a543c35d64 in __libc_start_main (/lib/x86_64-linux-gnu/libc.so.6+0x29d64) (BuildId: c495b62edadd6c356265942ec1282d98058a7b41)
    #4 0x61c4a9209390 in _start (/mnt/d/Document/Itb/OTODIDAK/Reinforcement Learning/Chapter 2/Bandit Problem Project/Exercise11_debug.exe+0xf390) (BuildId: b49ae60d170a1aac5fb31e70761f96d5784271fc)
```

The summary arrays are allocated on the heap, so they are not the cause. The distance between `bp` and `sp` is about 25.6 MB, well above the common default stack limit of 8 MB, which points to other variables that the author keeps on the stack. The author has decided not to move them to the heap, and not to run the 200000-step experiment, as the computation is too heavy for a laptop that is also running other things. The laptop may now breathe.

What is presented here instead is constant step-size $\epsilon$-greedy added to the parameter study on the stationary testbed over 100000 steps. Constant step size outperforms sample averaging at $\epsilon = 1/128$, is about equal at $1/64$, and performs worse from $1/32$ upwards.

The author still generates the entire average reward, cumulative reward and optimal action. It is quite messy, but the author will still present it here for those who want to look at it.
<p align="center">
  <img src="figures/Exercise11.png">
</p>

The result with the addition of the constant step-size $\epsilon$-greedy with $\alpha = 0.1$ can be seen in the figure below
<p align="center">
  <img src="figures/Exercise11_Present.png" width="48%">
  <img src="figures/Exercise11_Present_2.png" width="48%">
</p>

The numerical result can be seen in these tables
### 1. ε-Greedy (Sample Averaging)

| Parameter (ε) | Average Reward | Optimal Action (%) |
|---:|---:|---:|
| 1/128 | 1.143199 | 95.45 |
| 1/64 | 1.224747 | 96.00 |
| 1/32 | 1.292157 | 95.60 |
| 1/16 | 1.311427 | 93.35 |
| 1/8 | 1.262318 | 86.75 |
| 1/4 | 1.103213 | 78.75 |

### 2. ε-Greedy (Constant Step Size α = 0.1)

| Parameter (ε) | Average Reward | Optimal Action (%) |
|---:|---:|---:|
| 1/128 | 1.234218 | 89.15 |
| 1/64 | 1.238461 | 87.95 |
| 1/32 | 1.284120 | 85.90 |
| 1/16 | 1.274663 | 83.10 |
| 1/8 | 1.244532 | 76.95 |
| 1/4 | 1.091726 | 65.45 |

### 3. Optimistic Initial Values

| Parameter (Q₀) | Average Reward | Optimal Action (%) |
|---:|---:|---:|
| 0.25 | 1.320943 | 79.40 |
| 0.50 | 1.396189 | 86.45 |
| 1 | 1.444236 | 91.80 |
| 2 | 1.403533 | 91.50 |
| 4 | 1.317137 | 92.00 |

### 4. Upper Confidence Bound (UCB)

| Parameter (c) | Average Reward | Optimal Action (%) |
|---:|---:|---:|
| 1/16 | 1.417456 | 71.70 |
| 1/8 | 1.424768 | 73.60 |
| 1/4 | 1.447300 | 80.15 |
| 1/2 | 1.476109 | 93.90 |
| 1 | 1.477077 | 98.95 |
| 2 | 1.387045 | 97.70 |
| 4 | 1.162737 | 96.20 |

### 5. Gradient Bandit

| Parameter (α) | Average Reward | Optimal Action (%) |
|---:|---:|---:|
| 1/32 | 1.104834 | 95.05 |
| 1/16 | 1.294558 | 93.40 |
| 1/8 | 1.385789 | 89.35 |
| 1/4 | 1.414857 | 84.80 |
| 1/2 | 1.386315 | 79.50 |
| 1 | 1.281200 | 67.65 |
| 2 | 1.108339 | 53.60 |
| 3 | 1.034032 | 46.60 |

# License
The source code is released under the MIT License (see `LICENSE`). The files `figures/*_Reference.png` are taken from Sutton and Barto, *Reinforcement Learning: An Introduction* (2nd ed.), licensed under [CC BY-NC-ND 2.0](https://creativecommons.org/licenses/by-nc-nd/2.0/), and are not covered by the MIT License.