public class StatModuleJNI {
    static { System.loadLibrary("statmodulejni"); }  

    public native double avg(double[] data);
    public native double variance(double[] data);
    public native double median(double[] data);
    public native void convolve(double[] signal, double[] kernel, double[] out);
    public native void averageFilter(double[] signal, int window, double[] out);
    public native double distance(double[] a, double[] b);
    public native double angle(double[] a, double[] b);
    public native double dotProduct(double[] a, double[] b);

    public static void main(String[] args) {
        StatModuleJNI sm = new StatModuleJNI();

        double[] data = {1, 2, 3, 4, 5};
        System.out.println("Average: " + sm.avg(data));
        System.out.println("Variance: " + sm.variance(data));
        System.out.println("Median: " + sm.median(data));

        double[] signal = {1, 2, 3, 4, 5};
        double[] kernel = {1, 1};
        double[] out = new double[signal.length];
        sm.convolve(signal, kernel, out);
        System.out.println("Convolution: " + java.util.Arrays.toString(out));
    }
}
