#include <stdio.h>
#include <math.h>

#define WIDTH 1920
#define HEIGHT 1080
#define CURVE_POINTS 150

typedef struct
{
    float x;
    float y;
} Point;

typedef struct
{
    float r;
    float g;
    float b;
} RGB;

typedef struct
{
    RGB color;
    Point control[4];
} Bezier;

Point calculateBezier(float t, const Bezier *curve);
float getDistance(const Point *a, const Point *b);
RGB renderPixel(const Point *pixel,
                const Point samples[],
                const RGB *curveColor);

// Вспомогательная функция, чтобы цвета не вылетали за пределы 0-255
int clamp(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return value;
}

int main(void)
{
    Point samples[CURVE_POINTS];

    Bezier line = {
        {0.15f, 0.75f, 1.0f},
        {
            {0.05f, 0.75f},
            {0.25f, 0.15f},
            {0.75f, 0.85f},
            {0.95f, 0.25f}
        }
    };

    for (int i = 0; i < CURVE_POINTS; i++)
    {
        float t = (float)i / (CURVE_POINTS - 1);
        samples[i] = calculateBezier(t, &line);
    }

    // Открываем файл НАПРЯМУЮ в бинарном режиме 'wb', минуя баги консоли Windows
    FILE *f = fopen("render.ppm", "wb");
    if (f == NULL) {
        printf("Ошибка открытия файла на запись!\n");
        return 1;
    }

    // Записываем заголовок с чистыми '\n'
    fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            Point current = {
                (float)x / WIDTH,
                (float)y / HEIGHT
            };

            RGB color = renderPixel(&current, samples, &line.color);

            // Безопасное приведение с ограничением до 255
            int ri = clamp((int)(color.r * 255.999f));
            int gi = clamp((int)(color.g * 255.999f));
            int bi = clamp((int)(color.b * 255.999f));

            fprintf(f, "%d %d %d\n", ri, gi, bi);
        }
    }

    fclose(f);
    printf("Файл render.ppm успешно сохранен в папку с программой!\n");

    return 0;
}

Point calculateBezier(float t, const Bezier *curve)
{
    float u = 1.0f - t;

    float b0 = u * u * u;
    float b1 = 3.0f * u * u * t;
    float b2 = 3.0f * u * t * t;
    float b3 = t * t * t;

    Point result;

    result.x =
        b0 * curve->control[0].x +
        b1 * curve->control[1].x +
        b2 * curve->control[2].x +
        b3 * curve->control[3].x;

    result.y =
        b0 * curve->control[0].y +
        b1 * curve->control[1].y +
        b2 * curve->control[2].y +
        b3 * curve->control[3].y;

    return result;
}

float getDistance(const Point *a, const Point *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

RGB renderPixel(const Point *pixel,
                const Point samples[],
                const RGB *curveColor)
{
    RGB background = {0.03f, 0.04f, 0.08f};

    float minDistance = 1000.0f;

    for (int i = 0; i < CURVE_POINTS; i++)
    {
        float d = getDistance(pixel, &samples[i]);

        if (d < minDistance)
        {
            if (d < minDistance) { minDistance = d; }
        }
    }

    float radius = 0.03f;

    float intensity =
        expf(-(minDistance * minDistance) /
             (2.0f * radius * radius));

    RGB result;

    result.r =
        background.r * (1.0f - intensity) +
        curveColor->r * intensity;

    result.g =
        background.g * (1.0f - intensity) +
        curveColor->g * intensity;

    result.b =
        background.b * (1.0f - intensity) +
        curveColor->b * intensity;

    return result;
}