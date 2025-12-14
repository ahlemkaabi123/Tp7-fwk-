#include "StatModuleJNI.h"
#include <stdio.h>

JNIEXPORT jdouble JNICALL Java_StatModuleJNI_avg
  (JNIEnv *env, jobject obj, jdoubleArray data) {
    jsize len = (*env)->GetArrayLength(env, data);
    jdouble *arr = (*env)->GetDoubleArrayElements(env, data, NULL);
    jdouble sum = 0;
    for (int i = 0; i < len; i++) sum += arr[i];
    (*env)->ReleaseDoubleArrayElements(env, data, arr, 0);
    return sum / len;
}

JNIEXPORT jdouble JNICALL Java_StatModuleJNI_variance
  (JNIEnv *env, jobject obj, jdoubleArray data) {
    jsize len = (*env)->GetArrayLength(env, data);
    jdouble *arr = (*env)->GetDoubleArrayElements(env, data, NULL);
    jdouble sum = 0, avg = 0;
    for (int i = 0; i < len; i++) sum += arr[i];
    avg = sum / len;
    double var = 0;
    for (int i = 0; i < len; i++) var += (arr[i] - avg) * (arr[i] - avg);
    (*env)->ReleaseDoubleArrayElements(env, data, arr, 0);
    return var / len;
}

JNIEXPORT jdouble JNICALL Java_StatModuleJNI_median
  (JNIEnv *env, jobject obj, jdoubleArray data) {
    jsize len = (*env)->GetArrayLength(env, data);
    jdouble *arr = (*env)->GetDoubleArrayElements(env, data, NULL);
    // Tri simple
    for (int i = 0; i < len-1; i++)
        for (int j = i+1; j < len; j++)
            if (arr[i] > arr[j]) {
                double tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
            }
    jdouble med = (len % 2 == 0) ? (arr[len/2 - 1] + arr[len/2]) / 2.0 : arr[len/2];
    (*env)->ReleaseDoubleArrayElements(env, data, arr, 0);
    return med;
}
