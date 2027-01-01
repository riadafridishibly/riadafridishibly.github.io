/* Plots from C programs in course pages. The plot appears in the output
   panel, where the program is when it calls plot_show(), or when it ends.

       #include <math.h>
       #include <plot.h>

       int main(void)
       {
           plot_title("Newton's method for sqrt(2)");
           plot_labels("iteration", "error");
           plot_log_y();
           double x = 1;
           for (int k = 0; k < 6; k++) {
               plot_add("error", k, fabs(x - sqrt(2)));
               x = (x + 2 / x) / 2;
           }
           plot_show();
       }

   Series
     plot_add(label, x, y)               adds a point to the line called label
     plot_line(label, xs, ys, n)         n points as a line
     plot_points(label, xs, ys, n)       n points as dots
     plot_values(label, ys, n)           a line through (0, ys[0]), (1, ys[1]), ...
     plot_function(label, f, a, b)       double f(double) from a to b
   The plot
     plot_title(text)
     plot_labels(x_label, y_label)
     plot_log_x(), plot_log_y()          logarithmic axes
     plot_xlim(min, max), plot_ylim(min, max)
     plot_show()                         draws the plot; later calls start a new one

   Labels are copied when called, so they can be built with snprintf into a
   buffer that's reused. Drawing happens in the page, not in the program, so
   plotting is fast; a plot holds at most a million points. */

#ifndef LEARN_PLOT_H
#define LEARN_PLOT_H

__attribute__((import_module("learn"), import_name("plot")))
void learn_plot_(int op, const char *text, const double *x, const double *y, int n);

enum {
    LEARN_PLOT_TITLE_, LEARN_PLOT_LABELS_, LEARN_PLOT_LOG_, LEARN_PLOT_XLIM_,
    LEARN_PLOT_YLIM_, LEARN_PLOT_LINE_, LEARN_PLOT_POINTS_, LEARN_PLOT_ADD_,
    LEARN_PLOT_SHOW_
};

static inline void plot_title(const char *text) { learn_plot_(LEARN_PLOT_TITLE_, text, 0, 0, 0); }

static inline void plot_labels(const char *x_label, const char *y_label)
{
    learn_plot_(LEARN_PLOT_LABELS_, x_label, 0, 0, 0);
    learn_plot_(LEARN_PLOT_LABELS_, y_label, 0, 0, 1);
}

static inline void plot_log_x(void) { learn_plot_(LEARN_PLOT_LOG_, 0, 0, 0, 0); }
static inline void plot_log_y(void) { learn_plot_(LEARN_PLOT_LOG_, 0, 0, 0, 1); }

static inline void plot_xlim(double min, double max)
{
    learn_plot_(LEARN_PLOT_XLIM_, 0, &min, &max, 0);
}

static inline void plot_ylim(double min, double max)
{
    learn_plot_(LEARN_PLOT_YLIM_, 0, &min, &max, 0);
}

static inline void plot_line(const char *label, const double *xs, const double *ys, int n)
{
    learn_plot_(LEARN_PLOT_LINE_, label, xs, ys, n);
}

static inline void plot_points(const char *label, const double *xs, const double *ys, int n)
{
    learn_plot_(LEARN_PLOT_POINTS_, label, xs, ys, n);
}

static inline void plot_values(const char *label, const double *ys, int n)
{
    learn_plot_(LEARN_PLOT_LINE_, label, 0, ys, n);
}

static inline void plot_add(const char *label, double x, double y)
{
    learn_plot_(LEARN_PLOT_ADD_, label, &x, &y, 1);
}

static inline void plot_function(const char *label, double (*f)(double), double a, double b)
{
    enum { N = 400 };
    double xs[N + 1], ys[N + 1];
    for (int i = 0; i <= N; i++) {
        xs[i] = a + (b - a) * i / N;
        ys[i] = f(xs[i]);
    }
    learn_plot_(LEARN_PLOT_LINE_, label, xs, ys, N + 1);
}

static inline void plot_show(void) { learn_plot_(LEARN_PLOT_SHOW_, 0, 0, 0, 0); }

#endif
