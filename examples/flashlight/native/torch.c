// Camera torch for the Blood flashlight, through Android's CameraManager (API 23+, no
// CAMERA permission needed for setTorchMode). Also wraps ANativeActivity_onCreate so we
// keep the activity pointer: the vendored ui.android host is compiled with
// -DANativeActivity_onCreate=blood_host_ANativeActivity_onCreate, and the real entry
// point below stores the activity and hands over to it.
#undef ANativeActivity_onCreate
#include <android/log.h>
#include <android/native_activity.h>
#include <jni.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TAG "BloodFlashlight"

void blood_host_ANativeActivity_onCreate(ANativeActivity *activity, void *saved, size_t saved_len);

static ANativeActivity *g_activity = NULL;

__attribute__((visibility("default"))) void ANativeActivity_onCreate(
    ANativeActivity *activity, void *saved, size_t saved_len) {
    g_activity = activity;
    blood_host_ANativeActivity_onCreate(activity, saved, saved_len);
}

static bool clear_exc(JNIEnv *env) {
    if ((*env)->ExceptionCheck(env)) {
        (*env)->ExceptionClear(env);
        return true;
    }
    return false;
}

// 1 torch switched, 0 no flash unit, -1 Android refused or no activity.
int32_t flashlight_torch_set(bool on) {
    ANativeActivity *act = g_activity;
    if (act == NULL || act->vm == NULL || act->clazz == NULL) return -1;
    JavaVM *vm = act->vm;
    JNIEnv *env = NULL;
    bool attached = false;
    if ((*vm)->GetEnv(vm, (void **)&env, JNI_VERSION_1_6) != JNI_OK) {
        if ((*vm)->AttachCurrentThread(vm, &env, NULL) != JNI_OK) return -1;
        attached = true;
    }
    int32_t result = -1;
    (*env)->PushLocalFrame(env, 32);

    jclass ctx_cls = (*env)->GetObjectClass(env, act->clazz);
    jmethodID get_service = (*env)->GetMethodID(env, ctx_cls, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
    if (clear_exc(env) || get_service == NULL) goto done;
    jobject cm = (*env)->CallObjectMethod(env, act->clazz, get_service, (*env)->NewStringUTF(env, "camera"));
    if (clear_exc(env) || cm == NULL) goto done;

    jclass cm_cls = (*env)->GetObjectClass(env, cm);
    jmethodID list_ids = (*env)->GetMethodID(env, cm_cls, "getCameraIdList", "()[Ljava/lang/String;");
    jmethodID get_chars = (*env)->GetMethodID(env, cm_cls, "getCameraCharacteristics",
        "(Ljava/lang/String;)Landroid/hardware/camera2/CameraCharacteristics;");
    jmethodID set_torch = (*env)->GetMethodID(env, cm_cls, "setTorchMode", "(Ljava/lang/String;Z)V");
    if (clear_exc(env) || list_ids == NULL || get_chars == NULL || set_torch == NULL) goto done;

    jclass cc_cls = (*env)->FindClass(env, "android/hardware/camera2/CameraCharacteristics");
    if (clear_exc(env) || cc_cls == NULL) goto done;
    jfieldID flash_f = (*env)->GetStaticFieldID(env, cc_cls, "FLASH_INFO_AVAILABLE",
        "Landroid/hardware/camera2/CameraCharacteristics$Key;");
    jmethodID cc_get = (*env)->GetMethodID(env, cc_cls, "get",
        "(Landroid/hardware/camera2/CameraCharacteristics$Key;)Ljava/lang/Object;");
    jclass bool_cls = (*env)->FindClass(env, "java/lang/Boolean");
    jmethodID bool_val = bool_cls != NULL ? (*env)->GetMethodID(env, bool_cls, "booleanValue", "()Z") : NULL;
    if (clear_exc(env) || flash_f == NULL || cc_get == NULL || bool_val == NULL) goto done;
    jobject flash_key = (*env)->GetStaticObjectField(env, cc_cls, flash_f);

    jobjectArray ids = (jobjectArray)(*env)->CallObjectMethod(env, cm, list_ids);
    if (clear_exc(env) || ids == NULL) goto done;
    jsize n = (*env)->GetArrayLength(env, ids);
    result = 0;
    for (jsize i = 0; i < n; i++) {
        jobject id = (*env)->GetObjectArrayElement(env, ids, i);
        jobject chars = (*env)->CallObjectMethod(env, cm, get_chars, id);
        if (clear_exc(env) || chars == NULL) continue;
        jobject has = (*env)->CallObjectMethod(env, chars, cc_get, flash_key);
        if (clear_exc(env) || has == NULL) continue;
        if (!(*env)->CallBooleanMethod(env, has, bool_val)) { clear_exc(env); continue; }
        (*env)->CallVoidMethod(env, cm, set_torch, id, on ? JNI_TRUE : JNI_FALSE);
        if (clear_exc(env)) {
            __android_log_print(ANDROID_LOG_WARN, TAG, "setTorchMode refused");
            result = -1;
        } else {
            result = 1;
        }
        break;
    }

done:
    (*env)->PopLocalFrame(env, NULL);
    if (attached) (*vm)->DetachCurrentThread(vm);
    return result;
}
