import java.lang.foreign.*;
import java.lang.invoke.MethodHandle;
import java.util.Arrays;

import static java.lang.foreign.ValueLayout.*;

public class SigFFM {

    public static void main(String[] args) throws Throwable {

        System.loadLibrary("sig");

        Linker linker = Linker.nativeLinker();
        SymbolLookup lookup = SymbolLookup.loaderLookup();

        System.out.println("=== Test FFM : avg ===");

        double[] data = {1, 2, 3, 4, 5};

        try (Arena arena = Arena.ofConfined()) {

            MemorySegment seg = arena.allocateFrom(JAVA_DOUBLE, data);

            MethodHandle avgHandle = linker.downcallHandle(
                    lookup.find("avg").orElseThrow(),
                    FunctionDescriptor.of(
                            JAVA_DOUBLE,
                            ADDRESS,
                            JAVA_INT
                    )
            );

            double avg = (double) avgHandle.invoke(seg, data.length);
            System.out.println("avg = " + avg);
        }

        System.out.println("\n=== Test FFM : convolution ===");

        double[] signal = {1, 2, 3, 4, 5};
        double[] kernel = {1, 1};

        try (Arena arena = Arena.ofConfined()) {

            MemorySegment s   = arena.allocateFrom(JAVA_DOUBLE, signal);
            MemorySegment k   = arena.allocateFrom(JAVA_DOUBLE, kernel);
            MemorySegment out = arena.allocate(JAVA_DOUBLE, signal.length);

            MethodHandle convHandle = linker.downcallHandle(
                    lookup.find("convolve").orElseThrow(),
                    FunctionDescriptor.ofVoid(
                            ADDRESS, JAVA_INT,
                            ADDRESS, JAVA_INT,
                            ADDRESS
                    )
            );

            convHandle.invoke(
                    s, signal.length,
                    k, kernel.length,
                    out
            );

            double[] result = out.toArray(JAVA_DOUBLE);
            System.out.println("Résultat convolution : " + Arrays.toString(result));
        }
    }
}
