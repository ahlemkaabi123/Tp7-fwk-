import java.lang.foreign.*;
import java.lang.invoke.*;
import java.nio.file.Path;
import java.util.Arrays;

public class StatModuleFFM {

    private final SymbolLookup libLookup;

    public StatModuleFFM(String libPath) throws Exception {
        System.load(Path.of(libPath).toAbsolutePath().toString()); 
        libLookup = SymbolLookup.loaderLookup(); 
    }

    private double callAvg(double[] data) throws Throwable {
        try (ResourceScope scope = ResourceScope.newConfinedScope()) {
            MemorySegment array = MemorySegment.ofArray(data);
            MethodHandle mh = Linker.nativeLinker().downcallHandle(
                    libLookup.find("avg_c").orElseThrow(),
                    FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE, ValueLayout.ADDRESS, ValueLayout.JAVA_INT)
            );
            return (double) mh.invoke(array.address(), data.length);
        }
    }

    public static void main(String[] args) throws Throwable {
        StatModuleFFM sm = new StatModuleFFM("libmodule.so");
        double[] data = {1, 2, 3, 4, 5};

        double avg = sm.callAvg(data);
        System.out.println("Average (FFM): " + avg);
    }
}
