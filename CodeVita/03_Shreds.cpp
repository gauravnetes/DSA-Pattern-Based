#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <map>
#include <numeric>
#include <vector>

using namespace std;

const long double PI = acosl(-1.0L);
const long double EPS = 1e-9L;

struct Point {
    long long x;
    long long y;
};

int shredCount;
vector<vector<Point>> shredVertices;
vector<vector<long double>> shredAngles;
vector<vector<Point>> shredNormalizedShape;
vector<long long> shredDoubleArea;

// Current tiling state for backtracking
vector<int> activeSubset;
long long axisUX, axisUY, axisVX, axisVY;
long long rectLimitU, rectLimitV;
vector<Point> rectCorners;
vector<int> anchorVertexIdx;
vector<long long> relMinU, relMaxU, relMinV, relMaxV;

vector<vector<Point>> placedPolygons;
vector<int> placedShredIds;
vector<array<long long, 4>> placedBounds;  // {minX, maxX, minY, maxY}
vector<bool> shredUsed;

long long crossProduct(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

long long dotProduct(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

bool samePoint(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

bool comparePoints(Point a, Point b) {
    return (a.x != b.x) ? (a.x < b.x) : (a.y < b.y);
}

long long getGcd(long long a, long long b) {
    a = llabs(a);
    b = llabs(b);
    while (b != 0) {
        long long rem = a % b;
        a = b;
        b = rem;
    }
    return a;
}

int getSign(long long val) {
    if (val > 0) return 1;
    if (val < 0) return -1;
    return 0;
}

bool isPointOnSegment(Point p, Point a, Point b) {
    Point ab = {b.x - a.x, b.y - a.y};
    Point ap = {p.x - a.x, p.y - a.y};
    if (crossProduct(ab, ap) != 0) return false;
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool isPointOnBoundary(Point p, const vector<Point>& poly) {
    int count = (int)poly.size();
    for (int i = 0; i < count; i++) {
        if (isPointOnSegment(p, poly[i], poly[(i + 1) % count])) return true;
    }
    return false;
}

// Checks if scaled point q2 (= 2 * q) is strictly inside unscaled polygon poly
bool isScaledPointStrictlyInside(Point q2, const vector<Point>& poly) {
    int count = (int)poly.size();
    for (int i = 0; i < count; i++) {
        Point a = {poly[i].x * 2, poly[i].y * 2};
        Point b = {poly[(i + 1) % count].x * 2, poly[(i + 1) % count].y * 2};
        if (isPointOnSegment(q2, a, b)) return false;
    }

    bool inside = false;
    for (int i = 0; i < count; i++) {
        Point a = {poly[i].x * 2, poly[i].y * 2};
        Point b = {poly[(i + 1) % count].x * 2, poly[(i + 1) % count].y * 2};
        if ((a.y > q2.y) != (b.y > q2.y)) {
            long long leftSide = (q2.y - a.y) * (b.x - a.x);
            long long rightSide = (q2.x - a.x) * (b.y - a.y);
            if (b.y > a.y) {
                if (leftSide > rightSide) inside = !inside;
            } else {
                if (leftSide < rightSide) inside = !inside;
            }
        }
    }
    return inside;
}

bool isPointStrictlyInside(Point p, const vector<Point>& poly) {
    return isScaledPointStrictlyInside({p.x * 2, p.y * 2}, poly);
}

bool segmentsCrossProperly(Point a, Point b, Point c, Point d) {
    Point ab = {b.x - a.x, b.y - a.y};
    Point cd = {d.x - c.x, d.y - c.y};
    int s1 = getSign(crossProduct(ab, {c.x - a.x, c.y - a.y}));
    int s2 = getSign(crossProduct(ab, {d.x - a.x, d.y - a.y}));
    int s3 = getSign(crossProduct(cd, {a.x - c.x, a.y - c.y}));
    int s4 = getSign(crossProduct(cd, {b.x - c.x, b.y - c.y}));
    return (s1 * s2 < 0) && (s3 * s4 < 0);
}

bool segmentsOverlapSameDirection(Point a1, Point a2, Point b1, Point b2) {
    Point dirA = {a2.x - a1.x, a2.y - a1.y};
    Point dirB = {b2.x - b1.x, b2.y - b1.y};
    if (crossProduct(dirA, dirB) != 0) return false;
    if (crossProduct(dirA, {b1.x - a1.x, b1.y - a1.y}) != 0) return false;
    if (dotProduct(dirA, dirB) <= 0) return false;

    if (a1.x != a2.x) {
        return min(max(a1.x, a2.x), max(b1.x, b2.x)) >
               max(min(a1.x, a2.x), min(b1.x, b2.x));
    }
    return min(max(a1.y, a2.y), max(b1.y, b2.y)) >
           max(min(a1.y, a2.y), min(b1.y, b2.y));
}

bool hasSubEdgeInside(const vector<Point>& polyA, const vector<Point>& polyB) {
    int sizeA = (int)polyA.size();
    int sizeB = (int)polyB.size();
    for (int i = 0; i < sizeA; i++) {
        Point startPt = polyA[i];
        Point endPt = polyA[(i + 1) % sizeA];
        vector<Point> splitPoints = {startPt, endPt};

        for (int j = 0; j < sizeB; j++) {
            if (isPointOnSegment(polyB[j], startPt, endPt)) {
                splitPoints.push_back(polyB[j]);
            }
        }
        sort(splitPoints.begin(), splitPoints.end(), comparePoints);
        splitPoints.erase(unique(splitPoints.begin(), splitPoints.end(), samePoint),
                          splitPoints.end());

        for (int j = 0; j + 1 < (int)splitPoints.size(); j++) {
            Point midScaled2 = {splitPoints[j].x + splitPoints[j + 1].x,
                                splitPoints[j].y + splitPoints[j + 1].y};
            if (isScaledPointStrictlyInside(midScaled2, polyB)) return true;
        }
    }
    return false;
}

bool polygonsOverlap(const vector<Point>& polyA, const array<long long, 4>& boxA,
                     const vector<Point>& polyB, const array<long long, 4>& boxB) {
    if (boxA[1] <= boxB[0] || boxB[1] <= boxA[0] ||
        boxA[3] <= boxB[2] || boxB[3] <= boxA[2]) {
        return false;
    }

    int sizeA = (int)polyA.size();
    int sizeB = (int)polyB.size();
    for (int i = 0; i < sizeA; i++) {
        Point a1 = polyA[i], a2 = polyA[(i + 1) % sizeA];
        for (int j = 0; j < sizeB; j++) {
            Point b1 = polyB[j], b2 = polyB[(j + 1) % sizeB];
            if (segmentsCrossProperly(a1, a2, b1, b2)) return true;
            if (segmentsOverlapSameDirection(a1, a2, b1, b2)) return true;
        }
    }

    for (Point p : polyA) {
        if (isPointStrictlyInside(p, polyB)) return true;
    }
    for (Point p : polyB) {
        if (isPointStrictlyInside(p, polyA)) return true;
    }

    if (hasSubEdgeInside(polyA, polyB)) return true;
    if (hasSubEdgeInside(polyB, polyA)) return true;
    return false;
}

pair<long long, long long> projectToRectFrame(Point p) {
    return {axisUX * p.x + axisUY * p.y, axisVX * p.x + axisVY * p.y};
}

long double getRectInteriorAngle(Point p) {
    auto coords = projectToRectFrame(p);
    int touchingSides = (coords.first == 0) + (coords.first == rectLimitU) +
                        (coords.second == 0) + (coords.second == rectLimitV);
    if (touchingSides == 2) return PI * 0.5L;
    if (touchingSides == 1) return PI;
    return 2.0L * PI;
}

long double getCoveredAngleAt(Point p, int placedIdx) {
    const auto& poly = placedPolygons[placedIdx];
    int shredId = placedShredIds[placedIdx];
    int count = (int)poly.size();

    for (int i = 0; i < count; i++) {
        if (samePoint(poly[i], p)) return shredAngles[shredId][i];
    }
    if (isPointOnBoundary(p, poly)) return PI;
    if (isPointStrictlyInside(p, poly)) return 2.0L * PI;
    return 0.0L;
}

bool findNextUncoveredPoint(Point& targetPoint, long double& missingAngle) {
    vector<pair<pair<long long, long long>, Point>> candidates;
    for (Point corner : rectCorners) {
        candidates.push_back({projectToRectFrame(corner), corner});
    }
    for (const auto& poly : placedPolygons) {
        for (Point v : poly) {
            candidates.push_back({projectToRectFrame(v), v});
        }
    }

    sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });

    for (size_t i = 0; i < candidates.size(); i++) {
        if (i > 0 && samePoint(candidates[i].second, candidates[i - 1].second)) {
            continue;
        }
        Point pt = candidates[i].second;
        long double requiredAngle = getRectInteriorAngle(pt);
        long double totalCovered = 0.0L;

        for (int idx = 0; idx < (int)placedPolygons.size(); idx++) {
            totalCovered += getCoveredAngleAt(pt, idx);
        }
        if (totalCovered < requiredAngle - EPS) {
            targetPoint = pt;
            missingAngle = requiredAngle - totalCovered;
            return true;
        }
    }
    return false;
}

bool shapesEqual(const vector<Point>& a, const vector<Point>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (!samePoint(a[i], b[i])) return false;
    }
    return true;
}

bool searchTiling(int placedCount) {
    int subsetSize = (int)activeSubset.size();
    if (placedCount == subsetSize) return true;

    Point anchor;
    long double missingAngle = 0.0L;
    if (!findNextUncoveredPoint(anchor, missingAngle)) return false;

    auto anchorProj = projectToRectFrame(anchor);

    for (int i = 0; i < subsetSize; i++) {
        if (shredUsed[i]) continue;

        int currentShred = activeSubset[i];
        bool duplicateShape = false;
        for (int j = 0; j < i; j++) {
            if (!shredUsed[j] &&
                shapesEqual(shredNormalizedShape[activeSubset[j]],
                            shredNormalizedShape[currentShred])) {
                duplicateShape = true;
                break;
            }
        }
        if (duplicateShape) continue;

        int vIdx = anchorVertexIdx[i];
        if (shredAngles[currentShred][vIdx] > missingAngle + EPS) continue;

        if (anchorProj.first + relMinU[i] < 0 ||
            anchorProj.first + relMaxU[i] > rectLimitU ||
            anchorProj.second + relMinV[i] < 0 ||
            anchorProj.second + relMaxV[i] > rectLimitV) {
            continue;
        }

        const auto& basePoly = shredVertices[currentShred];
        long long shiftX = anchor.x - basePoly[vIdx].x;
        long long shiftY = anchor.y - basePoly[vIdx].y;

        vector<Point> shiftedPoly(basePoly.size());
        long long minX = (1LL << 60), maxX = -(1LL << 60);
        long long minY = (1LL << 60), maxY = -(1LL << 60);

        for (size_t k = 0; k < basePoly.size(); k++) {
            Point np = {basePoly[k].x + shiftX, basePoly[k].y + shiftY};
            shiftedPoly[k] = np;
            minX = min(minX, np.x);
            maxX = max(maxX, np.x);
            minY = min(minY, np.y);
            maxY = max(maxY, np.y);
        }
        array<long long, 4> shiftedBox = {minX, maxX, minY, maxY};

        bool hasConflict = false;
        for (int idx = 0; idx < (int)placedPolygons.size(); idx++) {
            if (polygonsOverlap(shiftedPoly, shiftedBox,
                                placedPolygons[idx], placedBounds[idx])) {
                hasConflict = true;
                break;
            }
        }
        if (hasConflict) continue;

        shredUsed[i] = true;
        placedPolygons.push_back(move(shiftedPoly));
        placedShredIds.push_back(currentShred);
        placedBounds.push_back(shiftedBox);

        if (searchTiling(placedCount + 1)) return true;

        placedPolygons.pop_back();
        placedShredIds.pop_back();
        placedBounds.pop_back();
        shredUsed[i] = false;
    }
    return false;
}

bool tryRectangleConfiguration(long long dirX, long long dirY,
                               long long unitsU, long long unitsV) {
    axisUX = dirX;
    axisUY = dirY;
    axisVX = -dirY;
    axisVY = dirX;

    long long unitLenSq = dirX * dirX + dirY * dirY;
    rectLimitU = unitsU * unitLenSq;
    rectLimitV = unitsV * unitLenSq;

    rectCorners = {
        {0, 0},
        {unitsU * axisUX, unitsU * axisUY},
        {unitsU * axisUX + unitsV * axisVX, unitsU * axisUY + unitsV * axisVY},
        {unitsV * axisVX, unitsV * axisVY}
    };

    int subsetSize = (int)activeSubset.size();
    anchorVertexIdx.resize(subsetSize);
    relMinU.resize(subsetSize);
    relMaxU.resize(subsetSize);
    relMinV.resize(subsetSize);
    relMaxV.resize(subsetSize);

    for (int i = 0; i < subsetSize; i++) {
        const auto& poly = shredVertices[activeSubset[i]];
        int bestIdx = 0;
        auto bestProj = projectToRectFrame(poly[0]);
        long long minU = bestProj.first, maxU = bestProj.first;
        long long minV = bestProj.second, maxV = bestProj.second;

        for (int k = 1; k < (int)poly.size(); k++) {
            auto curProj = projectToRectFrame(poly[k]);
            if (curProj < bestProj) {
                bestProj = curProj;
                bestIdx = k;
            }
            minU = min(minU, curProj.first);
            maxU = max(maxU, curProj.first);
            minV = min(minV, curProj.second);
            maxV = max(maxV, curProj.second);
        }

        if (maxU - minU > rectLimitU || maxV - minV > rectLimitV) {
            return false;
        }

        anchorVertexIdx[i] = bestIdx;
        relMinU[i] = minU - bestProj.first;
        relMaxU[i] = maxU - bestProj.first;
        relMinV[i] = minV - bestProj.second;
        relMaxV[i] = maxV - bestProj.second;
    }

    placedPolygons.clear();
    placedShredIds.clear();
    placedBounds.clear();
    shredUsed.assign(subsetSize, false);
    return searchTiling(0);
}

void addShred(vector<Point> pts) {
    long long doubleArea = 0;
    int count = (int)pts.size();
    for (int i = 0; i < count; i++) {
        doubleArea += crossProduct(pts[i], pts[(i + 1) % count]);
    }
    if (doubleArea < 0) {
        reverse(pts.begin(), pts.end());
        doubleArea = -doubleArea;
    }

    // Simplify consecutive duplicate or collinear vertices
    bool removed = true;
    while (removed && pts.size() >= 3) {
        removed = false;
        int curSize = (int)pts.size();
        for (int i = 0; i < curSize; i++) {
            Point prevPt = pts[(i - 1 + curSize) % curSize];
            Point currPt = pts[i];
            Point nextPt = pts[(i + 1) % curSize];
            Point edge1 = {currPt.x - prevPt.x, currPt.y - prevPt.y};
            Point edge2 = {nextPt.x - currPt.x, nextPt.y - currPt.y};
            if (samePoint(currPt, prevPt) || crossProduct(edge1, edge2) == 0) {
                pts.erase(pts.begin() + i);
                removed = true;
                break;
            }
        }
    }

    int finalSize = (int)pts.size();
    vector<long double> angles(finalSize);
    for (int i = 0; i < finalSize; i++) {
        Point prevPt = pts[(i - 1 + finalSize) % finalSize];
        Point currPt = pts[i];
        Point nextPt = pts[(i + 1) % finalSize];
        long double aNext = atan2l((long double)(nextPt.y - currPt.y),
                                   (long double)(nextPt.x - currPt.x));
        long double aPrev = atan2l((long double)(prevPt.y - currPt.y),
                                   (long double)(prevPt.x - currPt.x));
        long double interior = aPrev - aNext;
        if (interior < 0) interior += 2.0L * PI;
        angles[i] = interior;
    }

    int minVertex = 0;
    for (int i = 1; i < finalSize; i++) {
        if (comparePoints(pts[i], pts[minVertex])) minVertex = i;
    }
    vector<Point> normalized(finalSize);
    for (int i = 0; i < finalSize; i++) {
        Point p = pts[(minVertex + i) % finalSize];
        normalized[i] = {p.x - pts[minVertex].x, p.y - pts[minVertex].y};
    }

    shredVertices.push_back(move(pts));
    shredAngles.push_back(move(angles));
    shredNormalizedShape.push_back(move(normalized));
    shredDoubleArea.push_back(doubleArea);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> shredCount)) return 0;

    for (int i = 0; i < shredCount; i++) {
        int vertexCount;
        cin >> vertexCount;
        vector<Point> rawVertices(vertexCount);
        for (int j = 0; j < vertexCount; j++) {
            cin >> rawVertices[j].x >> rawVertices[j].y;
        }
        addShred(move(rawVertices));
    }

    // Generate all non-empty subsets with integer total area, largest first
    vector<pair<long long, int>> candidateSubsets;
    int totalMasks = 1 << shredCount;
    for (int mask = 1; mask < totalMasks; mask++) {
        long long sumDoubleArea = 0;
        for (int i = 0; i < shredCount; i++) {
            if (mask & (1 << i)) sumDoubleArea += shredDoubleArea[i];
        }
        if (sumDoubleArea > 0 && sumDoubleArea % 2 == 0) {
            candidateSubsets.push_back({sumDoubleArea / 2, mask});
        }
    }

    sort(candidateSubsets.begin(), candidateSubsets.end(),
         [](const auto& a, const auto& b) { return a.first > b.first; });

    for (const auto& item : candidateSubsets) {
        long long targetArea = item.first;
        int mask = item.second;

        activeSubset.clear();
        map<pair<long long, long long>, long long> edgeDirectionTotals;

        for (int i = 0; i < shredCount; i++) {
            if (!(mask & (1 << i))) continue;
            activeSubset.push_back(i);
            const auto& poly = shredVertices[i];
            int count = (int)poly.size();
            for (int j = 0; j < count; j++) {
                long long dx = poly[(j + 1) % count].x - poly[j].x;
                long long dy = poly[(j + 1) % count].y - poly[j].y;
                long long g = getGcd(dx, dy);
                edgeDirectionTotals[{dx / g, dy / g}] += g;
            }
        }

        // Every edge direction must balance its exact opposite direction
        bool isBalanced = true;
        for (const auto& entry : edgeDirectionTotals) {
            pair<long long, long long> opposite = {-entry.first.first,
                                                   -entry.first.second};
            auto it = edgeDirectionTotals.find(opposite);
            if (it == edgeDirectionTotals.end() || it->second != entry.second) {
                isBalanced = false;
                break;
            }
        }
        if (!isBalanced) continue;

        for (const auto& entry : edgeDirectionTotals) {
            long long dirX = entry.first.first;
            long long dirY = entry.first.second;
            if (!(dirX > 0 && dirY >= 0)) continue;

            auto perpIt = edgeDirectionTotals.find({-dirY, dirX});
            if (perpIt == edgeDirectionTotals.end()) continue;

            long long unitLenSq = dirX * dirX + dirY * dirY;
            if (targetArea % unitLenSq != 0) continue;

            long long scaledArea = targetArea / unitLenSq;
            long long maxUnitsU = entry.second;
            long long maxUnitsV = perpIt->second;

            for (long long u = 1; u * u <= scaledArea; u++) {
                if (scaledArea % u != 0) continue;
                long long v = scaledArea / u;

                if (u <= maxUnitsU && v <= maxUnitsV) {
                    if (tryRectangleConfiguration(dirX, dirY, u, v)) {
                        cout << targetArea;
                        return 0;
                    }
                }
                if (u != v && v <= maxUnitsU && u <= maxUnitsV) {
                    if (tryRectangleConfiguration(dirX, dirY, v, u)) {
                        cout << targetArea;
                        return 0;
                    }
                }
            }
        }
    }

    cout << 0;
    return 0;
}