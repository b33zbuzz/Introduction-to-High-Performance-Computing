require(ggplot2)
require(hadron)
require(dplyr)

impls <- c("critical","atomic","reduction")
pinnings <- c("close", "spread")
nts <- 2^seq(0,8)

dat <- data.frame()

for ( pinning in pinnings  ){
  for( nt in nts ){
    fname <- sprintf("data/vector_sqnorm_nt%d_%s.txt", nt, pinning)
    if(file.exists(fname)){
      dat <- rbind(dat,
                   dplyr::mutate(read.table(fname, header = TRUE),
                                 nt = nt,
                                 impl = hadron::escapeLatexSpecials(impl),
                                 pinning = hadron::escapeLatexSpecials(pinning))
                   )
    }
  }
}

dat <- dplyr::mutate(dat, impl = factor(impl, levels = impls))

seq_dat <- read.table("data/vector_sqnorm_sequential.txt", header = TRUE) %>%
           dplyr::mutate(impl = factor(impl, levels = impls),
                         nt = 1,
                         tag = hadron::escapeLatexSpecials("no_openmp"),
                         pinning = "close")

x_ticks <- 2^seq(-10,30,by=2)
x_ticklabels <- sprintf("$2^{%d}$", seq(-10,30,by=2))

y_ticks <- as.vector(outer(c(1,2,5),10^seq(-10,20)))
y_ticklabels <- as.vector(outer(X=c(1,2,5),Y=seq(-10,20),
                                FUN=function(x,y){
                                  sprintf("$%d \\times 10^{%d}$",x,y)
                                })
                         )

nt_ranges <- data.frame(nt_min = c(1,4,32),
                        nt_max = c(4,32,256))

nt1_dat <- dplyr::filter(dat, nt == 1 & pinning == "close") %>%
           dplyr::mutate(tag = "openmp")
nt1_dat <- rbind(nt1_dat, seq_dat)

# L1 (per core), L2 (per core), L3 (close), L3 (spread)
nt1_caches <- data.frame(KiB = c(32,512,16*1024),
                         label = c("L1", "L2", "L3"),
                         y = rep(30,3))

tikzfiles <- hadron::tikz.init("vector_sqnorm_nt1", width = 5, height = 3.5)
p <- ggplot2::ggplot(nt1_dat,
                     aes(x = KiB, y = gb_s, colour = tag, shape = impl, linetype = impl)) +
     ggplot2::geom_vline(data = nt1_caches, aes(xintercept = KiB),
                         linetype = "dashed",
                         colour = "darkorchid4") +
     ggplot2::geom_label(data = nt1_caches,
                         aes(x = KiB,
                             y = y,
                             label = label),
                         size = 2,
                         hjust = 0.5,
                         colour = "darkorchid4",
                         inherit.aes = FALSE) +
     ggplot2::geom_point() +
     ggplot2::geom_line() +
     ggplot2::theme_bw() +
     ggplot2::scale_x_continuous(transform = "log2",
                                 breaks = x_ticks,
                                 labels = x_ticklabels) +
     ggplot2::scale_y_continuous(n.breaks = 20) +
     ggplot2::labs(title = "Single-threaded vector sqnorm with(out) OpenMP",
                   x = "Working Set [KiB]",
                   y = "Effective Memory Bandwidth [GB/s]",
                   colour = "OpenMP",
                   shape = "Implementation",
                   linetype = "Implementation")
plot(p)
tikz.finalize(tikzfiles)

tikzfiles <- hadron::tikz.init("vector_sqnorm_parallel", width = 12, height = 3)
for( y_transform in c("identity","log10") ){
  for( i in 1:nrow(nt_ranges) ){
    nt_min <- nt_ranges$nt_min[i]
    nt_max <- nt_ranges$nt_max[i]

    nt_dat <- dplyr::filter(dat, nt >= nt_min & nt <= nt_max)

    # L1 (per core), L2 (per core), L3 (close), L3 (spread)
    nt <- unique(nt_dat$nt)
    l1 <- c(nt*32)
    l2 <- c(nt*512)
    l3_close <- unique(ifelse(nt <= 128, 1024*nt*16/4, 512*1024))
    l3_spread <- unique(ifelse(nt <= 32, 1024*nt*16, 512*1024))
    y_label <- c(0,0,0)
    caches <- data.frame(KiB = c(l1,l2,l3_close,l3_spread),
                         label = c(rep("1", length(l1)),
                                   rep("2", length(l2)),
                                   rep("3c", length(l3_close)),
                                   rep("3s", length(l3_spread)))) %>%
              dplyr::mutate(y = ifelse(y_transform == "log10", 3e-3, rep(y_label[i], n())))

    p <- ggplot2::ggplot(nt_dat,
                         aes(x = KiB, y = gb_s, colour = as.factor(nt), shape = pinning, linetype = pinning)) +
         ggplot2::facet_wrap(. ~ impl, ncol = 3, scales = 'free_y') +
         ggplot2::geom_vline(data = caches, aes(xintercept = KiB),
                             linetype = "dashed",
                             colour = "darkorchid4") +
         ggplot2::geom_label(data = caches,
                             aes(x = KiB,
                                 y = y,
                                 label = label),
                             size = 2,
                             hjust = 0.5,
                             colour = "darkorchid4",
                             inherit.aes = FALSE) +
         ggplot2::geom_point() +
         ggplot2::geom_line() +
         ggplot2::theme_bw() +
         ggplot2::scale_x_continuous(transform = "log2",
                                     breaks = x_ticks,
                                     labels = x_ticklabels) +
         ggplot2::labs(x = "Working Set [KiB]",
                       y = "Effective Memory Bandwidth [GB/s]",
                       colour = "$N_{\\mathrm{threads}}$",
                       shape = "Pinning",
                       linetype = "Pinning")
    if( y_transform == "log10" ){
      p <- p + ggplot2::scale_y_continuous(transform = y_transform,
                                           breaks = y_ticks,
                                           labels = y_ticklabels)
    } else {
      p <- p + ggplot2::scale_y_continuous(n.breaks = 20)
    }

    plot(p)
  }
}
hadron::tikz.finalize(tikzfiles)

tikzfiles <- hadron::tikz.init("vector_sqnorm_scaling", width = 9, height = 3.5)
for( nelem in c(4, 4096, 32768, 262144, 2097152) ){
  ws_dat <- dplyr::filter(dat, n == nelem)

  ws_nt1_dat <- list()
  for( implementation in unique(ws_dat$impl) ){
    ws_nt1_dat[[implementation]] <- list()
    for( pin in unique(ws_dat$pinning) ){
      ws_nt1_dat[[implementation]][[pin]] <- dplyr::filter(ws_dat, 
                                                           nt == 1 & impl == implementation & pinning == pin )
    }
  }

  ws_dat <- dplyr::group_by(ws_dat, impl, nt, pinning) %>%
            dplyr::mutate(speedup = gb_s / 
                          ws_nt1_dat[[impl]][[pinning]]$gb_s) %>%
            dplyr::ungroup()

  scalings <- c(2^seq(-10,-1), nts)

  p <- ggplot2::ggplot(ws_dat,
                       aes(x = nt, y = speedup, colour = as.factor(impl), shape = pinning, linetype = pinning)) +
       ggplot2::facet_wrap(. ~ impl, ncol = 3) +
       ggplot2::geom_point() +
       ggplot2::geom_line() +
       ggplot2::theme_bw() +
       ggplot2::scale_x_continuous(transform = "log2",
                                   breaks = nts,
                                   labels = nts) +
       ggplot2::scale_y_continuous(transform = "log2",
                                   breaks = scalings,
                                   labels = scalings) +
       ggplot2::labs(title = ifelse(nelem < 262144,
                                    sprintf("$n = %d, %.2f$ KiB vector", nelem, nelem * 8 / 1024),
                                    sprintf("$n = %d, %.2f$ MiB vector", nelem, nelem * 8 / 1024^2)),
                     x = "$N_\\mathrm{threads}$",
                     y = "Speedup ($N_\\mathrm{threads} / N_1$)",
                     colour = "Implementation",
                     shape = "Pinning",
                     linetype = "Pinning")
  plot(p)
}
hadron::tikz.finalize(tikzfiles)
 
