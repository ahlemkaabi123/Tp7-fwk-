JNI:

	Pros: Widely used, stable, supported in all Java versions.

	Cons: Verbose, error-prone, manual memory management, no automatic resource cleanup.

FFM (Java 25 preview):

	Pros: Safer memory handling (scopes), cleaner API, easier to call arbitrary native functions, supports arrays and buffers natively.

	Cons: Still in preview, requires Java 25+, less widespread adoption.

Conclusion:
	For modern Java projects that can use Java 25, FFM is preferable because it is safer, more maintainable, and reduces boilerplate. JNI remains useful for legacy systems or when using older Java versions.
