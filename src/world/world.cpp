#include "world.hpp"
#include <math.h>
#include <float.h>

// Collision shapes generated from the SlapArena map layout (colliders.json).
// Units are metres and match slaparena-map.glb drawn at the origin, without rotation.

struct Point2 { float x, z; };
struct Island { const Point2 *poly; int count; float topY; };
struct Cylinder { float x, z, r, top, jump; };
struct Box { float x, z, w, d, bottom, top, ry; };

static const Point2 kIslandPolys[][56] = {
    { // main
        {49.460f, 0.000f}, {47.230f, 5.320f}, {45.690f, 10.430f}, {44.480f, 15.570f}, {42.380f, 20.410f}, {39.290f, 24.690f},
        {36.090f, 28.780f}, {32.940f, 32.940f}, {28.940f, 36.290f}, {23.640f, 37.620f}, {18.000f, 37.370f}, {13.240f, 37.830f},
        {9.290f, 40.680f}, {5.050f, 44.830f}, {0.000f, 47.560f}, {-5.360f, 47.530f}, {-10.480f, 45.920f}, {-15.510f, 44.320f},
        {-20.600f, 42.780f}, {-25.370f, 40.370f}, {-29.520f, 37.010f}, {-33.610f, 33.610f}, {-38.180f, 30.450f}, {-42.310f, 26.590f},
        {-44.070f, 21.230f}, {-42.950f, 15.030f}, {-40.990f, 9.360f}, {-40.770f, 4.590f}, {-42.540f, 0.000f}, {-44.190f, -4.980f},
        {-44.010f, -10.040f}, {-42.350f, -14.820f}, {-40.510f, -19.510f}, {-38.610f, -24.260f}, {-35.840f, -28.580f}, {-32.110f, -32.110f},
        {-28.420f, -35.640f}, {-25.310f, -40.280f}, {-21.920f, -45.520f}, {-17.150f, -49.010f}, {-11.190f, -49.010f}, {-5.250f, -46.590f},
        {-0.000f, -44.440f}, {4.950f, -43.890f}, {9.990f, -43.780f}, {14.880f, -42.520f}, {19.310f, -40.110f}, {23.580f, -37.530f},
        {27.840f, -34.910f}, {31.450f, -31.450f}, {33.750f, -26.910f}, {35.590f, -22.360f}, {38.810f, -18.690f}, {43.890f, -15.360f},
        {48.700f, -11.120f}, {50.650f, -5.710f},
    },
    { // sat0
        {52.590f, 42.430f}, {52.490f, 43.560f}, {52.160f, 44.650f}, {51.810f, 45.710f}, {51.450f, 46.770f}, {50.830f, 47.710f},
        {49.830f, 48.330f}, {48.730f, 48.730f}, {47.910f, 49.300f}, {47.390f, 50.320f}, {46.810f, 51.520f}, {45.910f, 52.380f},
        {44.770f, 52.670f}, {43.580f, 52.670f}, {42.430f, 52.700f}, {41.270f, 52.730f}, {40.120f, 52.550f}, {39.030f, 52.150f},
        {37.950f, 51.740f}, {36.800f, 51.390f}, {35.750f, 50.810f}, {35.110f, 49.750f}, {34.950f, 48.400f}, {34.870f, 47.180f},
        {34.430f, 46.280f}, {33.610f, 45.510f}, {32.890f, 44.610f}, {32.590f, 43.540f}, {32.590f, 42.430f}, {32.620f, 41.320f},
        {32.660f, 40.200f}, {32.930f, 39.110f}, {33.430f, 38.100f}, {33.900f, 37.070f}, {34.190f, 35.860f}, {34.590f, 34.590f},
        {35.440f, 33.660f}, {36.750f, 33.380f}, {38.130f, 33.500f}, {39.310f, 33.510f}, {40.320f, 33.170f}, {41.340f, 32.790f},
        {42.430f, 32.700f}, {43.510f, 32.860f}, {44.570f, 33.050f}, {45.640f, 33.270f}, {46.620f, 33.720f}, {47.440f, 34.460f},
        {48.220f, 35.170f}, {49.250f, 35.610f}, {50.580f, 35.930f}, {51.810f, 36.540f}, {52.450f, 37.610f}, {52.490f, 38.910f},
        {52.390f, 40.160f}, {52.460f, 41.300f},
    },
    { // sat1
        {-32.980f, 43.840f}, {-33.180f, 45.040f}, {-33.840f, 46.120f}, {-34.600f, 47.070f}, {-34.950f, 48.120f}, {-34.860f, 49.480f},
        {-34.870f, 50.990f}, {-35.460f, 52.220f}, {-36.560f, 52.970f}, {-37.790f, 53.480f}, {-38.930f, 54.040f}, {-40.070f, 54.620f},
        {-41.300f, 54.950f}, {-42.580f, 55.050f}, {-43.840f, 55.150f}, {-45.130f, 55.280f}, {-46.410f, 55.090f}, {-47.480f, 54.250f},
        {-48.260f, 53.020f}, {-48.970f, 52.000f}, {-49.950f, 51.510f}, {-51.230f, 51.230f}, {-52.410f, 50.670f}, {-53.200f, 49.720f},
        {-53.720f, 48.600f}, {-54.230f, 47.480f}, {-54.730f, 46.330f}, {-54.980f, 45.100f}, {-54.980f, 43.840f}, {-55.040f, 42.580f},
        {-55.290f, 41.230f}, {-55.370f, 39.810f}, {-54.770f, 38.580f}, {-53.490f, 37.780f}, {-52.080f, 37.270f}, {-51.020f, 36.660f},
        {-50.280f, 35.770f}, {-49.490f, 34.850f}, {-48.470f, 34.220f}, {-47.340f, 33.850f}, {-46.200f, 33.500f}, {-45.040f, 33.190f},
        {-43.840f, 33.150f}, {-42.670f, 33.420f}, {-41.510f, 33.640f}, {-40.220f, 33.490f}, {-38.710f, 33.190f}, {-37.260f, 33.370f},
        {-36.240f, 34.310f}, {-35.670f, 35.670f}, {-35.210f, 36.960f}, {-34.570f, 38.020f}, {-33.900f, 39.050f}, {-33.470f, 40.210f},
        {-33.280f, 41.430f}, {-33.120f, 42.630f},
    },
    { // sat2
        {-33.190f, -42.430f}, {-32.490f, -41.310f}, {-31.960f, -40.040f}, {-32.100f, -38.820f}, {-32.830f, -37.810f}, {-33.680f, -36.930f},
        {-34.400f, -36.030f}, {-35.120f, -35.120f}, {-36.010f, -34.380f}, {-37.020f, -33.820f}, {-38.020f, -33.260f}, {-39.030f, -32.700f},
        {-40.150f, -32.450f}, {-41.340f, -32.770f}, {-42.430f, -33.410f}, {-43.400f, -33.780f}, {-44.440f, -33.610f}, {-45.640f, -33.250f},
        {-46.850f, -33.260f}, {-47.860f, -33.780f}, {-48.730f, -34.530f}, {-49.600f, -35.260f}, {-50.460f, -36.030f}, {-51.150f, -36.950f},
        {-51.650f, -37.990f}, {-52.200f, -39.010f}, {-52.890f, -40.040f}, {-53.380f, -41.200f}, {-53.190f, -42.430f}, {-52.370f, -43.550f},
        {-51.460f, -44.490f}, {-50.980f, -45.420f}, {-50.850f, -46.480f}, {-50.620f, -47.570f}, {-50.040f, -48.500f}, {-49.260f, -49.260f},
        {-48.480f, -50.020f}, {-47.660f, -50.760f}, {-46.690f, -51.280f}, {-45.630f, -51.580f}, {-44.600f, -51.950f}, {-43.580f, -52.640f},
        {-42.430f, -53.410f}, {-41.160f, -53.660f}, {-39.990f, -53.100f}, {-39.040f, -52.120f}, {-38.170f, -51.280f}, {-37.220f, -50.720f},
        {-36.260f, -50.170f}, {-35.460f, -49.400f}, {-34.820f, -48.500f}, {-34.210f, -47.590f}, {-33.630f, -46.670f}, {-33.320f, -45.620f},
        {-33.390f, -44.490f}, {-33.500f, -43.440f},
    },
    { // sat3
        {57.290f, -44.550f}, {56.780f, -43.170f}, {56.470f, -41.830f}, {56.160f, -40.490f}, {55.560f, -39.250f}, {54.760f, -38.140f},
        {53.970f, -37.040f}, {53.150f, -35.950f}, {52.030f, -35.170f}, {50.590f, -34.930f}, {49.170f, -34.960f}, {48.020f, -34.640f},
        {47.030f, -33.690f}, {45.900f, -32.610f}, {44.550f, -32.050f}, {43.160f, -32.190f}, {41.820f, -32.600f}, {40.490f, -32.950f},
        {39.160f, -33.360f}, {37.940f, -34.030f}, {36.860f, -34.900f}, {35.730f, -35.730f}, {34.510f, -36.540f}, {33.530f, -37.630f},
        {33.260f, -39.110f}, {33.640f, -40.730f}, {34.020f, -42.150f}, {33.860f, -43.350f}, {33.290f, -44.550f}, {32.930f, -45.860f},
        {33.070f, -47.170f}, {33.510f, -48.410f}, {33.940f, -49.660f}, {34.440f, -50.900f}, {35.210f, -52.000f}, {36.180f, -52.920f},
        {37.070f, -53.930f}, {37.830f, -55.250f}, {38.750f, -56.580f}, {40.090f, -57.290f}, {41.690f, -57.090f}, {43.210f, -56.450f},
        {44.550f, -56.050f}, {45.840f, -56.040f}, {47.160f, -56.000f}, {48.420f, -55.610f}, {49.570f, -54.980f}, {50.710f, -54.350f},
        {51.820f, -53.670f}, {52.700f, -52.700f}, {53.270f, -51.510f}, {53.850f, -50.390f}, {54.880f, -49.520f}, {56.290f, -48.660f},
        {57.420f, -47.490f}, {57.710f, -46.030f},
    },
    { // north
        {13.440f, -70.000f}, {14.510f, -68.360f}, {14.930f, -66.590f}, {14.340f, -64.980f}, {13.210f, -63.640f}, {12.160f, -62.360f},
        {11.270f, -61.010f}, {10.220f, -59.780f}, {8.920f, -58.820f}, {7.550f, -57.990f}, {6.210f, -57.110f}, {4.760f, -56.390f},
        {3.120f, -56.330f}, {1.470f, -56.990f}, {0.000f, -57.710f}, {-1.380f, -57.750f}, {-2.930f, -57.180f}, {-4.640f, -56.750f},
        {-6.230f, -57.060f}, {-7.580f, -57.940f}, {-8.820f, -58.940f}, {-10.110f, -59.890f}, {-11.290f, -61.000f}, {-12.170f, -62.350f},
        {-12.940f, -63.770f}, {-13.900f, -65.140f}, {-14.880f, -66.600f}, {-15.240f, -68.280f}, {-14.560f, -70.000f}, {-13.310f, -71.500f},
        {-12.370f, -72.820f}, {-12.090f, -74.230f}, {-12.010f, -75.790f}, {-11.540f, -77.250f}, {-10.620f, -78.470f}, {-9.580f, -79.580f},
        {-8.540f, -80.710f}, {-7.350f, -81.700f}, {-5.940f, -82.340f}, {-4.480f, -82.820f}, {-3.110f, -83.630f}, {-1.670f, -84.820f},
        {-0.000f, -85.710f}, {1.760f, -85.580f}, {3.300f, -84.480f}, {4.610f, -83.180f}, {5.920f, -82.280f}, {7.320f, -81.650f},
        {8.630f, -80.830f}, {9.690f, -79.690f}, {10.600f, -78.460f}, {11.540f, -77.250f}, {12.290f, -75.920f}, {12.530f, -74.380f},
        {12.410f, -72.830f}, {12.590f, -71.420f},
    },
};

static const Island kIslands[] = {
    { kIslandPolys[0], 56, 0.0000f }, // main
    { kIslandPolys[1], 56, 0.5000f }, // sat0
    { kIslandPolys[2], 56, 1.5000f }, // sat1
    { kIslandPolys[3], 56, -0.5000f }, // sat2
    { kIslandPolys[4], 56, 1.0000f }, // sat3
    { kIslandPolys[5], 56, 5.0000f }, // north
};
static const int kIslandCount = (int)(sizeof(kIslands) / sizeof(kIslands[0]));

static const Cylinder kCylinders[] = {
    { 0.0000f, -16.0000f, 7.2000f, 15.7000f, 0.0000f }, // tower
    { -26.0000f, 12.0000f, 1.3000f, 3.8200f, 0.0000f }, // pillar
    { -19.0000f, -20.0000f, 1.3000f, 4.5200f, 0.0000f }, // pillar
    { -10.0000f, 28.0000f, 1.3000f, 5.2200f, 0.0000f }, // pillar
    { 2.0000f, 26.0000f, 1.3000f, 5.9200f, 0.0000f }, // pillar
    { 14.0000f, -24.0000f, 1.3000f, 3.8200f, 0.0000f }, // pillar
    { 24.0000f, 10.0000f, 1.3000f, 4.5200f, 0.0000f }, // pillar
    { 28.0000f, -12.0000f, 1.3000f, 5.2200f, 0.0000f }, // pillar
    { -30.0000f, -8.0000f, 1.3000f, 5.9200f, 0.0000f }, // pillar
    { -14.0000f, 12.0000f, 1.3000f, 3.8200f, 0.0000f }, // pillar
    { 12.0000f, 12.0000f, 1.3000f, 4.5200f, 0.0000f }, // pillar
    { -22.0000f, 24.0000f, 1.3000f, 5.2200f, 0.0000f }, // pillar
    { 20.0000f, 22.0000f, 1.3000f, 5.9200f, 0.0000f }, // pillar
    { -34.0000f, 4.0000f, 1.3000f, 3.8200f, 0.0000f }, // pillar
    { 34.0000f, 4.0000f, 1.3000f, 4.5200f, 0.0000f }, // pillar
    { 0.0000f, -70.0000f, 4.5000f, 5.4200f, 0.0000f }, // altar
    { 4.0000f, -10.0000f, 1.7500f, 0.4500f, 30.0000f }, // jump_pad
    { -10.0000f, 14.0000f, 1.7500f, 0.4500f, 30.0000f }, // jump_pad
    { 18.0000f, 12.0000f, 1.7500f, 0.4500f, 30.0000f }, // jump_pad
    { 39.4300f, 45.4300f, 1.7500f, 0.9500f, 30.0000f }, // jump_pad
    { -40.8400f, 45.8400f, 1.7500f, 1.9500f, 30.0000f }, // jump_pad
    { -40.4300f, -45.4300f, 1.7500f, -0.0500f, 30.0000f }, // jump_pad
    { 47.5500f, -42.5500f, 1.7500f, 1.4500f, 30.0000f }, // jump_pad
    { 0.0000f, 0.0000f, 1.4500f, 1.0000f, 0.0000f }, // sweeper_hub
    { 42.4300f, 42.4300f, 1.4500f, 1.5000f, 0.0000f }, // sweeper_hub
    { -43.8400f, 43.8400f, 1.4500f, 2.5000f, 0.0000f }, // sweeper_hub
    { -42.4300f, -42.4300f, 1.4500f, 0.5000f, 0.0000f }, // sweeper_hub
    { 44.5500f, -44.5500f, 1.4500f, 2.0000f, 0.0000f }, // sweeper_hub
    { -5.0000f, -75.0000f, 1.4500f, 6.0000f, 0.0000f }, // sweeper_hub
    { 0.0000f, -16.0000f, 1.4500f, 16.6000f, 0.0000f }, // sweeper_hub
    { 37.4300f, 38.4300f, 0.7500f, 1.9000f, 0.0000f }, // brazier
    { -48.8400f, 47.8400f, 0.7500f, 2.9000f, 0.0000f }, // brazier
    { -37.4300f, -38.4300f, 0.7500f, 0.9000f, 0.0000f }, // brazier
    { 49.5500f, -48.5500f, 0.7500f, 2.4000f, 0.0000f }, // brazier
    { -9.0000f, -61.0000f, 0.7500f, 6.4000f, 0.0000f }, // brazier
    { 9.0000f, -61.0000f, 0.7500f, 6.4000f, 0.0000f }, // brazier
};

static const int kCylinderCount = (int)(sizeof(kCylinders) / sizeof(kCylinders[0]));

static const Box kBoxes[] = {
    { -8.0000f, 18.0000f, 0.8200f, 0.8200f, -0.0045f, 0.8200f, -2.4000f }, // crate
    { -6.4000f, 19.3000f, 0.7900f, 0.7900f, -0.0040f, 0.7900f, -1.9200f }, // crate
    { -8.6000f, 20.2000f, 1.0100f, 1.0100f, -0.0006f, 1.0100f, -2.5800f }, // crate
    { 16.0000f, -8.0000f, 0.7200f, 0.7200f, 0.0047f, 0.7200f, 4.8000f }, // crate
    { 17.4000f, -9.2000f, 1.0900f, 1.0900f, 0.0041f, 1.0900f, 5.2200f }, // crate
    { 12.0000f, -14.0000f, 1.1800f, 1.1800f, 0.0024f, 1.1800f, 3.6000f }, // crate
    { 30.0000f, 22.0000f, 1.3000f, 1.3000f, 0.0000f, 1.3000f, 9.0000f }, // crate
    { 31.4000f, 23.4000f, 1.0100f, 1.0100f, 0.0047f, 1.0100f, 9.4200f }, // crate
    { -28.0000f, 26.0000f, 1.1700f, 1.1700f, -0.0033f, 1.1700f, -8.4000f }, // crate
    { -26.6000f, 27.2000f, 1.2500f, 1.2500f, -0.0001f, 1.2500f, -7.9800f }, // crate
    { -36.0000f, -12.0000f, 0.7200f, 0.7200f, 0.0038f, 0.7200f, -10.8000f }, // crate
    { 8.0000f, 32.0000f, 1.1800f, 1.1800f, 0.0045f, 1.1800f, 2.4000f }, // crate
    { -4.0000f, -6.0000f, 5.0000f, 5.0000f, 0.0000f, 0.3500f, 0.2000f }, // spikes
    { 22.0000f, -2.0000f, 5.0000f, 5.0000f, 0.0000f, 0.3500f, 0.5000f }, // spikes
    { -24.0000f, -2.0000f, 5.0000f, 5.0000f, 0.0000f, 0.3500f, 0.9000f }, // spikes
    { 8.0000f, 20.0000f, 5.0000f, 5.0000f, 0.0000f, 0.3500f, 0.1000f }, // spikes
    { 4.0000f, -32.0000f, 5.0000f, 5.0000f, 0.0000f, 0.3500f, 0.3000f }, // spikes
    { 45.4300f, 40.4300f, 5.0000f, 5.0000f, 0.5000f, 0.8500f, 0.4000f }, // spikes
    { -44.4300f, -40.4300f, 5.0000f, 5.0000f, -0.5000f, -0.1500f, 0.1000f }, // spikes
    { 42.5500f, -47.5500f, 5.0000f, 5.0000f, 1.0000f, 1.3500f, 0.6000f }, // spikes
    { 5.0000f, -67.0000f, 5.0000f, 5.0000f, 5.0000f, 5.3500f, 0.2000f }, // spikes
    { 31.5200f, 31.5200f, 4.6000f, 1.6500f, 0.1400f, 0.5900f, 0.7850f }, // bridge_plank
    { 32.3200f, 32.3200f, 4.6000f, 1.6500f, 0.1800f, 0.6300f, 0.7850f }, // bridge_plank
    { 33.1300f, 33.1300f, 4.6000f, 1.6500f, 0.2100f, 0.6600f, 0.7850f }, // bridge_plank
    { 33.9400f, 33.9400f, 4.6000f, 1.6500f, 0.2500f, 0.7000f, 0.7850f }, // bridge_plank
    { 34.7500f, 34.7500f, 4.6000f, 1.6500f, 0.2900f, 0.7400f, 0.7850f }, // bridge_plank
    { 35.5600f, 35.5600f, 4.6000f, 1.6500f, 0.3200f, 0.7700f, 0.7850f }, // bridge_plank
    { 36.3700f, 36.3700f, 4.6000f, 1.6500f, 0.3600f, 0.8100f, 0.7850f }, // bridge_plank
    { -31.5700f, 31.5700f, 4.6000f, 1.6500f, 0.1800f, 0.6300f, -0.7850f }, // bridge_plank
    { -32.4800f, 32.4800f, 4.6000f, 1.6500f, 0.2900f, 0.7400f, -0.7850f }, // bridge_plank
    { -33.3900f, 33.3900f, 4.6000f, 1.6500f, 0.3900f, 0.8400f, -0.7850f }, // bridge_plank
    { -35.2000f, 35.2000f, 4.6000f, 1.6500f, 0.6100f, 1.0600f, -0.7850f }, // bridge_plank
    { -36.1100f, 36.1100f, 4.6000f, 1.6500f, 0.7100f, 1.1600f, -0.7850f }, // bridge_plank
    { -37.0200f, 37.0200f, 4.6000f, 1.6500f, 0.8200f, 1.2700f, -0.7850f }, // bridge_plank
    { -31.5200f, -31.5200f, 4.6000f, 1.6500f, 0.1100f, 0.5600f, -2.3560f }, // bridge_plank
    { -32.3200f, -32.3200f, 4.6000f, 1.6500f, 0.0700f, 0.5200f, -2.3560f }, // bridge_plank
    { -33.1300f, -33.1300f, 4.6000f, 1.6500f, 0.0400f, 0.4900f, -2.3560f }, // bridge_plank
    { -33.9400f, -33.9400f, 4.6000f, 1.6500f, 0.0000f, 0.4500f, -2.3560f }, // bridge_plank
    { -34.7500f, -34.7500f, 4.6000f, 1.6500f, -0.0400f, 0.4100f, -2.3560f }, // bridge_plank
    { -35.5600f, -35.5600f, 4.6000f, 1.6500f, -0.0700f, 0.3800f, -2.3560f }, // bridge_plank
    { -36.3700f, -36.3700f, 4.6000f, 1.6500f, -0.1100f, 0.3400f, -2.3560f }, // bridge_plank
    { 31.5700f, -31.5700f, 4.6000f, 1.6500f, 0.1600f, 0.6100f, -3.9270f }, // bridge_plank
    { 32.4800f, -32.4800f, 4.6000f, 1.6500f, 0.2300f, 0.6800f, -3.9270f }, // bridge_plank
    { 33.3900f, -33.3900f, 4.6000f, 1.6500f, 0.3000f, 0.7500f, -3.9270f }, // bridge_plank
    { 35.2000f, -35.2000f, 4.6000f, 1.6500f, 0.4500f, 0.9000f, -3.9270f }, // bridge_plank
    { 36.1100f, -36.1100f, 4.6000f, 1.6500f, 0.5200f, 0.9700f, -3.9270f }, // bridge_plank
    { 37.0200f, -37.0200f, 4.6000f, 1.6500f, 0.5900f, 1.0400f, -3.9270f }, // bridge_plank
    { 0.0000f, -44.0000f, 4.2000f, 2.3000f, 0.0500f, 0.7500f, -0.0800f }, // causeway_step
    { 0.7700f, -47.0000f, 3.4000f, 2.3000f, 0.6200f, 1.3200f, 0.1200f }, // causeway_step
    { -0.5500f, -53.0000f, 3.4000f, 2.3000f, 1.7800f, 2.4800f, 0.1200f }, // causeway_step
    { -0.7100f, -56.0000f, 4.2000f, 2.3000f, 2.3500f, 3.0500f, -0.0800f }, // causeway_step
    { 0.8000f, -62.0000f, 4.2000f, 2.3000f, 3.5000f, 4.2000f, -0.0800f }, // causeway_step
    { 0.2600f, -65.0000f, 3.4000f, 2.3000f, 4.0700f, 4.7700f, 0.1200f }, // causeway_step
};

static const int kBoxCount = (int)(sizeof(kBoxes) / sizeof(kBoxes[0]));

static bool PointInPoly(float x, float z, const Point2 *p, int n)
{
    bool inside = false;
    for (int i = 0, j = n - 1; i < n; j = i++)
    {
        float xi = p[i].x, zi = p[i].z;
        float xj = p[j].x, zj = p[j].z;
        bool crosses = ((zi > z) != (zj > z)) &&
                       (x < (xj - xi) * (z - zi) / (zj - zi) + xi);
        if (crosses) inside = !inside;
    }
    return inside;
}

static void ToBoxLocal(const Box &b, float wx, float wz, float &lx, float &lz)
{
    float c = cosf(b.ry), s = sinf(b.ry);
    float dx = wx - b.x, dz = wz - b.z;
    lx = c * dx - s * dz;
    lz = s * dx + c * dz;
}

static void ToBoxWorld(const Box &b, float lx, float lz, float &wx, float &wz)
{
    float c = cosf(b.ry), s = sinf(b.ry);
    wx = c * lx + s * lz;
    wz = -s * lx + c * lz;
}

float WorldSupportAt(float x, float z, float maxTop)
{
    float best = -FLT_MAX;
    for (int i = 0; i < kIslandCount; i++)
    {
        const Island &isl = kIslands[i];
        if (isl.topY <= maxTop + 0.001f && isl.topY > best &&
            PointInPoly(x, z, isl.poly, isl.count))
            best = isl.topY;
    }
    for (int i = 0; i < kCylinderCount; i++)
    {
        const Cylinder &c = kCylinders[i];
        if (c.top > maxTop + 0.001f || c.top <= best) continue;
        float dx = x - c.x, dz = z - c.z;
        if (dx * dx + dz * dz <= c.r * c.r) best = c.top;
    }
    for (int i = 0; i < kBoxCount; i++)
    {
        const Box &b = kBoxes[i];
        if (b.top > maxTop + 0.001f || b.top <= best) continue;
        float lx, lz;
        ToBoxLocal(b, x, z, lx, lz);
        if (fabsf(lx) <= b.w * 0.5f && fabsf(lz) <= b.d * 0.5f) best = b.top;
    }
    return best;
}

static bool WorldJumpPadAt(float x, float z, float feetY, float stepUp, float &launchVel)
{
    for (int i = 0; i < kCylinderCount; i++)
    {
        const Cylinder &c = kCylinders[i];
        if (c.jump <= 0.0f) continue;
        if (fabsf(feetY - c.top) > stepUp) continue;
        float dx = x - c.x, dz = z - c.z;
        if (dx * dx + dz * dz <= c.r * c.r)
        {
            launchVel = c.jump;
            return true;
        }
    }
    return false;
}

static void WorldResolveXZ(Vector3 &pos, float radius, float stepUp)
{
    const float headY = pos.y + 1.8f;
    for (int pass = 0; pass < 2; pass++)
    {
        for (int i = 0; i < kCylinderCount; i++)
        {
            const Cylinder &c = kCylinders[i];
            if (c.top <= pos.y + stepUp) continue;
            float dx = pos.x - c.x, dz = pos.z - c.z;
            float minDist = c.r + radius;
            float d2 = dx * dx + dz * dz;
            if (d2 < minDist * minDist)
            {
                float d = sqrtf(d2);
                if (d < 0.0001f) { dx = 1.0f; dz = 0.0f; d = 1.0f; }
                float push = minDist - d;
                pos.x += dx / d * push;
                pos.z += dz / d * push;
            }
        }
        for (int i = 0; i < kBoxCount; i++)
        {
            const Box &b = kBoxes[i];
            if (b.top <= pos.y + stepUp) continue;
            if (b.bottom >= headY) continue;
            float lx, lz;
            ToBoxLocal(b, pos.x, pos.z, lx, lz);
            float hw = b.w * 0.5f, hd = b.d * 0.5f;
            float cx = lx < -hw ? -hw : (lx > hw ? hw : lx);
            float cz = lz < -hd ? -hd : (lz > hd ? hd : lz);
            float dx = lx - cx, dz = lz - cz;
            float d2 = dx * dx + dz * dz;
            float pushX = 0.0f, pushZ = 0.0f;
            if (d2 > 0.000001f)
            {
                if (d2 >= radius * radius) continue;
                float d = sqrtf(d2);
                float push = radius - d;
                pushX = dx / d * push;
                pushZ = dz / d * push;
            }
            else
            {
                // Centre is inside the box: leave through the nearest face.
                float penX = hw - fabsf(lx);
                float penZ = hd - fabsf(lz);
                if (penX < penZ) pushX = (lx >= 0.0f ? 1.0f : -1.0f) * (penX + radius);
                else pushZ = (lz >= 0.0f ? 1.0f : -1.0f) * (penZ + radius);
            }
            float wx, wz;
            ToBoxWorld(b, pushX, pushZ, wx, wz);
            pos.x += wx;
            pos.z += wz;
        }
    }
}

void WorldUpdatePlayer(Vector3 &pos, float &velocityY, bool &isGrounded,
                              Vector2 movement, float moveSpeed, float gravity,
                              float jumpForce, bool jumpPressed, float dt)
{
    const float radius = 0.45f;
    if (dt > 0.1f) dt = 0.1f;
    bool wasGrounded = isGrounded;

    pos.x += movement.x * moveSpeed * dt;
    pos.z += movement.y * moveSpeed * dt;
    WorldResolveXZ(pos, radius, WORLD_STEP_UP);

    if (jumpPressed && isGrounded)
    {
        velocityY = jumpForce;
        isGrounded = false;
    }

    velocityY -= gravity * dt;
    float newY = pos.y + velocityY * dt;
    float support = WorldSupportAt(pos.x, pos.z, pos.y + WORLD_STEP_UP);

    if (velocityY <= 0.0f && support > -1e6f)
    {
        if (newY <= support)
        {
            newY = support;
            velocityY = 0.0f;
            isGrounded = true;
        }
        else if (wasGrounded && support >= pos.y - WORLD_STEP_UP)
        {
            newY = support;
            velocityY = 0.0f;
            isGrounded = true;
        }
        else isGrounded = false;
    }
    else isGrounded = false;
    pos.y = newY;

    float launchVel = 0.0f;
    if (isGrounded && WorldJumpPadAt(pos.x, pos.z, pos.y, WORLD_STEP_UP, launchVel))
    {
        velocityY = launchVel;
        isGrounded = false;
    }

    if (pos.y < WORLD_FALL_Y)
    {
        pos = { 0.0f, 0.0f, 6.0f };
        velocityY = 0.0f;
        isGrounded = true;
    }
}
